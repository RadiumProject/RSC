# Script language reference

What the compiler accepts for **s1** (*Advanced Warfare*).

## Source files
Plain text with LF or CRLF line ends. `.gsc` is a server script, `.csc` a client script, `.gsh` a header.

Names are **not case sensitive**: `Level` and `level` are the same. Strings keep their case. Macros are case sensitive.

Comments are `// line`, `/* block */` and `/@ doc @/`. They do not nest. A `\` at the end of a line joins the next one to it.

## Literals

| | |
|:--|:--|
|Integer|`42` `0x2A` `0b101010` `0o52` `1'000'000`|
|Float|`1.5` `.5` `2.0f` `1e5`|
|String|`"text"`, with `\n` `\t` `\r` `\"` `\\`|
|Vector|`( 1, 0.5, x )`|
|Other|`true` `false` `undefined` `[]`|

Integers have 32 bits.

## Statements
`if` / `else`, `while`, `do while`, `for`, `foreach`, `switch`, `break`, `continue`, `return` and `wait` work as in C, or as in the scripts of the game. All the parts of a `for` are optional.

```gsc
foreach ( item in list )
    use( item );

foreach ( key, item in list )
{
    if ( !isdefined( item ) )
        continue;

    switch ( item )
    {
        case 1:
        case "text":
            use( key );
            break;
        default:
            return;
    }
}

for ( i = 0; i < 10; i++ )
    wait 0.05;
```

## Operators
`+ - * / %`, `& | ^ ~ << >>`, `&& || !`, `== != < <= > >=`, `? :`, `++ --`, and `=` with all of its forms (`+=`, `<<=`, ...).

## Calls

```gsc
helper( 1, 2 );
thread helper( 1 );
self helper( 1 );
self thread helper( 1 );
result = [[ func ]]( 1 );
self thread [[ func ]]( 1 );

self notify( "event", 1 );
self endon( "event" );
self waittill( "event", value );
```

`value` is what comes with the event.

## Preprocessor
It works as the one of C:

- `#define` with and without parameters, `#x`, `a##b`, `...` with `__VA_ARGS__` and `__VA_OPT__`, and `#undef`.
- `#if`, `#ifdef`, `#ifndef`, `#elif`, `#elifdef`, `#elifndef`, `#else`, `#endif`, with `defined( X )` and integer math.
- `__FILE__`, `__LINE__`, `__DATE__`, `__TIME__`, and `S1`, the name of the game.
- `#pragma`, `#warning`, `#error` and `#line` are not supported.

`-D NAME=VALUE` on the command line defines a macro for every script.

```gsc
#ifdef S1
    use( 1 );
#endif
```

## Developer code
What is between `/#` and `#/` is left out unless the compiler runs with `--dev`. It can hold statements or whole functions. `/$` and `$/` do the same for `--dev=2`.

## Example

```gsc
#include maps\mp\_utility;
#using_animtree( "generic_human" );

main()
{
    level.player = undefined;
    level.idle = %generic_human_idle;
    level.name = &"MENU_NAME";

    thread maps\mp\gametypes\_hud::init();
    func = ::helper;
    far = maps\mp\_utility::get_players;
    self [[ func ]]( 1, 2 );
    waittillframeend;
    waitframe();
}

helper( a, b )
{
    return a + b;
}
```

- `#include` makes the functions of another script callable without its path. `#inline file;` pastes the code of `file.gsh`.
- Both are looked for in the `--workdir` directory. An `#include` can also be a compiled `.gscbin`.
- Builtin functions and methods are called by their name. As values they are `::print` as well.
