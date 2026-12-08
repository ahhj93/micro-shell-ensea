# micro-shell-ensea - "Ensea in the Shell" lab

A micro shell written in C that runs commands.

As recommended in the lab instructions, there is **one file per question**: `q1.c`, `q2.c`, etc. Each file starts from the previous one.

## Build and run

The program must be built on Linux (or WSL).

```sh
make          # builds every .c in the folder: q1.c -> q1, q2.c -> q2, ...
make q1       # builds a single question
make clean    # removes the executables
./q1
```

Compiler flags: `-Wall -Wextra -g` (warnings and debug information).

## Question 1 - Welcome message and prompt

`q1.c` prints the welcome message and then the `enseash % ` prompt, using `write`.

```bash
$ ./q1
Bienvenue dans le Shell ENSEA.
Pour quitter, tapez 'exit'.
enseash %
```