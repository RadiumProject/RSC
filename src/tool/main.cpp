// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#include "xsk/stdinc.hpp"
#include "xsk/utils/zlib.hpp"
#include "xsk/utils/file.hpp"
#include "xsk/utils/string.hpp"
#include "xsk/gsc/engine/s1_pc.hpp"
#include "xsk/version.hpp"
// cxxopts splits vector options on commas by default, which would break a
// define like -D 'F(a,b)=a+b'; NUL never shows up in an argument.
#define CXXOPTS_VECTOR_DELIMITER '\0'
#include "cxxopts.hpp"

namespace fs = std::filesystem;

namespace xsk
{

enum class result : i32 { success = 0, failure = 1 };

struct settings
{
    bool client{};
    bool dry_run{};
    bool zonetool{};
    u32 dev{};
    fs::path workdir;
    std::vector<std::string> defines;
};

// What one input turns into: files to write below 'compiled/', in order.
struct output
{
    struct file
    {
        fs::path path;
        std::vector<u8> data;
    };

    std::vector<file> files;
};

// Lines from different workers must not be mixed up.
auto print(std::FILE* stream, std::string const& line) -> void
{
    static std::mutex lock;
    auto const guard = std::lock_guard{ lock };
    std::fwrite(line.data(), 1, line.size(), stream);
}

auto to_vector(u8 const* data, usize size) -> std::vector<u8>
{
    return { data, data + size };
}

// Each worker thread owns one of these. Nothing in a context is shared between threads
// but the read only name tables and what the includes define.
struct worker
{
    worker(settings const& opts, std::shared_ptr<gsc::include_cache> includes)
        : opts_{ opts }, ctx_{ opts.client ? gsc::instance::client : gsc::instance::server }
    {
        auto const read = [this] (gsc::context const* ctx, std::string const& name) { return read_script(ctx, name); };

        ctx_.init(dev_build(opts.dev), read, opts.defines);
        ctx_.share_includes(std::move(includes));
    }

    auto compile(fs::path const& file, fs::path const& rel) -> output
    {
        auto data = utils::file::read(file);
        auto const outasm = ctx_.compiler().compile(file.string(), data);
        auto const [bytecode, stack, devmap] = ctx_.assembler().assemble(*outasm);
        auto const path = fs::path{ "s1" } / rel / file.filename();
        auto out = output{};

        if (opts_.zonetool)
        {
            out.files.push_back({ fs::path{ path }.replace_extension(".cgsc"), to_vector(bytecode.data, bytecode.size) });
            out.files.push_back({ fs::path{ path }.replace_extension(".cgsc.stack"), to_vector(stack.data, stack.size) });
            return out;
        }

        auto script = gsc::asset{};
        script.name = "GSC";
        script.bytecode = to_vector(bytecode.data, bytecode.size);
        script.buffer = utils::zlib::compress(to_vector(stack.data, stack.size));
        script.length = static_cast<u32>(stack.size);
        script.compressed_length = static_cast<u32>(script.buffer.size());
        script.bytecode_length = static_cast<u32>(script.bytecode.size());
        out.files.push_back({ fs::path{ path }.replace_extension(".gscbin"), script.serialize() });

        if ((ctx_.build() & gsc::build::dev_maps) != gsc::build::prod)
            out.files.push_back({ fs::path{ "developer_maps" } / fs::path{ path }.replace_extension(".gscmap"), to_vector(devmap.data, devmap.size) });

        return out;
    }

private:
    // -d/--dev takes the game's developer_script value: 1 keeps the '/# #/' blocks,
    // 2 also keeps the '/$ $/' ones.
    static auto dev_build(u32 level) -> gsc::build
    {
        switch (level)
        {
            case 0: return gsc::build::prod;
            case 1: return gsc::build::dev;
            default: return gsc::build::dev2;
        }
    }

    // An include can be source, or a script that was compiled before: then only its
    // '.gscbin' is there, under its own name or under the number the game knows it by.
    auto read_script(gsc::context const* ctx, std::string const& name) -> std::pair<gsc::buffer, std::vector<u8>>
    {
        auto const* const bin_ext = opts_.client ? ".cscbin" : ".gscbin";
        auto path = opts_.workdir / fs::path{ name };

        if (utils::file::exists(path))
            return { {}, utils::file::read(path) };

        auto const stem = fs::path{ name }.replace_extension("").generic_string();

        if (auto const id = ctx->token_id(stem); id > 0)
            path = opts_.workdir / (std::to_string(id) + bin_ext);

        if (!utils::file::exists(path))
            path = opts_.workdir / (stem + bin_ext);

        auto script = gsc::asset{};
        script.deserialize(utils::file::read(path));

        // the bytecode is handed out as a view, so it has to outlive this call
        bytecode_ = std::move(script.bytecode);
        return { { bytecode_.data(), bytecode_.size() }, utils::zlib::decompress(script.buffer, script.length) };
    }

    settings const& opts_;
    gsc::s1_pc::context ctx_;
    std::vector<u8> bytecode_;
};

struct job
{
    fs::path file;
    fs::path rel;
};

auto run_job(worker& wrk, settings const& opts, job const& item) -> result
{
    try
    {
        auto const out = wrk.compile(item.file, item.rel);

        if (!opts.dry_run)
        {
            for (auto const& file : out.files)
                utils::file::save(fs::path{ "compiled" } / file.path, file.data);
        }

        print(stdout, std::format("compiled {}\n", out.files.front().path.generic_string()));
        return result::success;
    }
    catch (std::exception const& e)
    {
        print(stderr, std::format("{} at {}\n", e.what(), item.file.generic_string()));
        return result::failure;
    }
}

auto is_source(fs::path const& file) -> bool
{
    auto const ext = file.extension();
    return ext == ".gsc" || ext == ".csc";
}

auto execute(settings const& opts, fs::path const& path, usize threads) -> result
{
    auto list = std::vector<job>{};

    if (fs::is_directory(path))
    {
        for (auto const& entry : fs::recursive_directory_iterator(path))
        {
            if (entry.is_regular_file() && is_source(entry.path()))
                list.push_back({ entry.path().generic_string(), entry.path().lexically_relative(path).remove_filename() });
        }
    }
    else if (fs::is_regular_file(path))
    {
        if (!is_source(path))
        {
            print(stderr, std::format("bad extension '{}'\n", path.extension().string()));
            return result::failure;
        }

        list.push_back({ path, {} });
    }
    else
    {
        print(stderr, std::format("bad path '{}'\n", path.generic_string()));
        return result::failure;
    }

    auto const includes = std::make_shared<gsc::include_cache>();
    auto next = std::atomic<usize>{ 0 };
    auto failed = std::atomic<bool>{ false };

    auto const work = [&] {
        try
        {
            auto wrk = worker{ opts, includes };

            for (auto i = next++; i < list.size(); i = next++)
            {
                if (run_job(wrk, opts, list[i]) != result::success)
                    failed = true;
            }
        }
        catch (std::exception const& e)
        {
            print(stderr, std::format("[ERROR] {}\n", e.what()));
            failed = true;
        }
    };

    {
        auto pool = std::vector<std::jthread>{};

        for (auto i = usize{ 1 }; i < std::min(threads, list.size()); i++)
            pool.emplace_back(work);

        work();
    }

    return failed ? result::failure : result::success;
}

// Scripts are small and share the memory bus, so past eight threads the time stays flat
// or gets worse.
auto default_threads() -> usize
{
    return std::clamp<usize>(std::thread::hardware_concurrency(), 1, 8);
}

auto branding() -> std::string
{
    return std::format("RSC {}, based on GSC Tool by xensik\n", XSK_VERSION_STR);
}

auto main(i32 argc, char** argv) -> result
{
    cxxopts::Options options("rsc", branding());
    options.custom_help("[OPTIONS...]");
    options.positional_help("<path>");
    options.set_width(120);

    options.add_options()
        ("i,instance", "Instance to use, server or client.", cxxopts::value<std::string>()->default_value("server"), "<instance>")
        ("p,path", "File or directory to compile.", cxxopts::value<std::string>())
        ("w,workdir", "Working directory for includes or headers.", cxxopts::value<std::string>()->default_value("."), "<path>")
        ("j,jobs", "Scripts to compile at the same time.", cxxopts::value<usize>()->default_value(std::to_string(default_threads())), "<count>")
        ("y,dry", "Dry run (do not write files).", cxxopts::value<bool>()->implicit_value("true"))
        ("d,dev", "Keep developer code and write a bytecode map. -d is 1 and keeps /# #/, --dev=2 also keeps /$ $/.", cxxopts::value<u32>()->default_value("0")->implicit_value("1"), "<level>")
        ("z,zonetool", "Write .cgsc files for zonetool.", cxxopts::value<bool>()->implicit_value("true"))
        ("D,define", "Define a preprocessor macro, repeatable. NAME alone is 1. Quote string values: -D 'NAME=\"text\"'.", cxxopts::value<std::vector<std::string>>(), "<NAME[=VALUE]>")
        ("g,game", "Accepted for old command lines, only s1 (or aw) is left.", cxxopts::value<std::string>()->default_value("s1"), "<game>")
        ("m,mode", "Accepted for old command lines, only comp is left.", cxxopts::value<std::string>()->default_value("comp"), "<mode>")
        ("s,system", "Accepted for old command lines, only pc is left.", cxxopts::value<std::string>()->default_value("pc"), "<system>")
        ("h,help", "Display help.")
        ("v,version", "Display version.");

    options.parse_positional({ "path" });

    auto const fail = [] (std::string const& text) {
        print(stderr, std::format("[ERROR] {}\n", text));
        return result::failure;
    };

    try
    {
        auto const args = options.parse(argc, argv);
        auto const text = [&] (char const* key) { return utils::string::to_lower(args[key].as<std::string>()); };

        if (argc == 1 || args.count("help"))
        {
            print(stdout, options.help() + '\n');
            return result::success;
        }

        if (args.count("version"))
        {
            print(stdout, branding());
            return result::success;
        }

        if (!args.count("path"))
            return fail("missing required argument <path>");

        if (text("game") != "s1" && text("game") != "aw")
            return fail(std::format("unknown game '{}'", text("game")));

        if (text("mode") != "comp")
            return fail(std::format("unknown mode '{}'", text("mode")));

        if (text("system") != "pc" && text("system") != "pc64")
            return fail(std::format("unknown system '{}'", text("system")));

        if (text("instance") != "server" && text("instance") != "client")
            return fail(std::format("unknown instance '{}'", text("instance")));

        auto opts = settings{};
        opts.client = text("instance") == "client";
        opts.dry_run = args["dry"].as<bool>();
        opts.zonetool = args["zonetool"].as<bool>();
        opts.dev = args["dev"].as<u32>();
        opts.workdir = fs::absolute(fs::path{ utils::string::fordslash(args["workdir"].as<std::string>()), fs::path::format::generic_format });

        if (opts.dev > 2)
            return fail(std::format("unknown developer level '{}'", opts.dev));

        if (args.count("define"))
            opts.defines = args["define"].as<std::vector<std::string>>();

        auto const path = fs::path{ utils::string::fordslash(args["path"].as<std::string>()), fs::path::format::generic_format };

        print(stdout, branding());
        return execute(opts, path, std::max<usize>(args["jobs"].as<usize>(), 1));
    }
    catch (std::exception const& e)
    {
        return fail(e.what());
    }
}

} // namespace xsk

auto main(int argc, char** argv) -> int
{
    try
    {
        return static_cast<int>(xsk::main(argc, argv));
    }
    catch (...)
    {
        std::fputs("[ERROR] unhandled exception\n", stderr);
        return 1;
    }
}
