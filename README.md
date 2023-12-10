<img src="assets/icon.svg" width="64" height="64" alt="">

# char54

A Rubik's cube in C. The name is the data structure: 54 stickers, one `char` each.

## Build

Needs a C99 compiler, `make` and a POSIX system.

```sh
make
make test
```

## Use

Run `./char54` for a prompt. Type moves in standard notation, such as `R U R' U'`,
or one of `scramble`, `undo`, `reset` and `quit`. `undo` takes back the whole last line.

Moves can also be given as arguments:

```
$ ./char54 "R U R' U'"
      U U L
      U U F
      U U F
B L L F F D R R U B R R
L L L F F U B R R B B B
L L L F F F U R R B B B
      D D R
      D D D
      D D D
```

## Layout

- `cube.c`: the stickers, the six turns and the printed net
- `moves.c`: notation and scrambles
- `main.c`: the program
- `test.c`: checks turns against known sequence orders, such as `R U` returning to solved after 105 repeats
