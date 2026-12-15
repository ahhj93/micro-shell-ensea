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

Compiler flags for `gcc`: `-Wall -Wextra -g` (warnings and debug information).

### Release binaries

`make release` builds the final version (`q6.c`) for three architectures, statically linked so they run on any Linux distribution:

```sh
make release  # enseash-linux-x86_64, enseash-linux-i386, enseash-linux-arm64
```

It needs the cross compilers (Debian/Ubuntu): `sudo apt install gcc-i686-linux-gnu gcc-aarch64-linux-gnu`.

## Question 1 - Welcome message and prompt

[`q1.c`](src/q1.c) prints the welcome message and then the `enseash % ` prompt, using `write`.

```bash
$ ./q1
Bienvenue dans le Shell ENSEA.
Pour quitter, tapez 'exit'.
enseash %
```

## Question 2 - REPL: read-eval-print loop

[`q2.c`](src/q2.c) adds the main loop.

1. **Read** (`read_command`): `read` on standard input, then the string is terminated with `'\0'` and the `'\n'` is removed.
2. **Execute** (`execute_command`):
   - `fork` creates a child process;
   - the child replaces itself with the program using `execlp`. If `execlp` returns, it has failed: the child prints the error and ends with `exit`;
   - the parent waits for this child with `waitpid`, so the child does not stay a zombie.
3. **Back to the prompt.**

```bash
enseash % date
Tue Dec  8 09:27:00 CET 2026
enseash %
```

## Question 3 - Leaving with `exit` or ctrl+d

[`q3.c`](src/q3.c) lets the user leave the shell cleanly, with the message `Bye bye...`.

- **ctrl+d**: this is the end-of-file (EOF) character, which makes `read` return 0. The shell prints a newline and exits.
- **`exit`**: `is_exit_command` compares the command with `strncmp`.

```
enseash % exit
Bye bye...
$
```

## Question 4 - Exit code or signal in the prompt

[`q4.c`](src/q4.c) shows in the prompt how the previous command ended.

- `waitpid` now fills an integer `status` instead of `NULL`.
- `display_prompt` decodes this status.

We have two main cases:
- The child exited normally: `WIFEXITED(status)` is true, and the exit code is `WEXITSTATUS(status)`.
- The child was killed by a signal: `WIFSIGNALED(status)` is true, and the signal number is `WTERMSIG(status)`.

The prompt is built with `snprintf`, then printed with `write_string`.

```bash
enseash % true
enseash [exit:0] % false
enseash [exit:1] % cat (killed from another terminal)
enseash [sign:15] %
```

## Question 5 - Elapsed time in the prompt

[`q5.c`](src/q5.c) adds the elapsed time in milliseconds to the prompt.

We use `clock_gettime` with `CLOCK_MONOTONIC` to get the time before and after the command execution. The difference is converted to milliseconds.

```bash
enseash % date
Tue Dec  8 11:07:05 CET 2026
enseash [exit:0|29 ms] % 
```

## Question 6 - Executing a complex command (with arguments)

[`q6.c`](src/q6.c) adds support for commands with arguments.

- **Parsing** (`parse_arguments`): `strtok` splits the input buffer with spaces (`" "`) into a `NULL`-terminated `arguments` array (up to `MAX_ARGUMENTS` define as 64).
- **Execution** (`execute_command`): `execlp` is replaced with `execvp(arguments[0], arguments)` so the child process receives its full argument list that we want to execute.

```bash
enseash % echo Hello world
Hello world
enseash [exit:0|20 ms] % 
```


## Question 7 - Redirections with `<` and `>`

[`q7.c`](src/q7.c) adds support for input and output redirections.

- **Parsing** (`parse_redirections`): The function identifies redirection operators `<` and `>` and extracts the corresponding file names.
- **Execution** (`execute_command`): The child process redirects its stdin and/or stdout to the specified files.

```bash
enseash % ls > filetext.txt
enseash [exit:0|15 ms] % wl -l < filetext.txt
8
```

## Contributors

<table>
  <tr>
    <td align="center" width="20%">
      <a href="https://github.com/Ahhj93"><img src="https://images.weserv.nl/?url=github.com/Ahhj93.png&amp;w=160&amp;h=160&amp;fit=cover&amp;mask=circle" width="80" alt=""><br><b>Bryan-Sowanna ING</b></a><br>
      <sub>@Ahhj93</sub>
    </td>
    <td align="center" width="20%">
      <a href="https://github.com/TritonKylian"><img src="https://images.weserv.nl/?url=github.com/TritonKylian.png&amp;w=160&amp;h=160&amp;fit=cover&amp;mask=circle" width="80" alt=""><br><b>Kylian TRITON</b></a><br>
      <sub>@TritonKylian</sub>
    </td>
  </tr>
</table>

## License

The source code is released under the [MIT License](LICENSE).

The lab instructions [`docs/EnseaSH.pdf`](docs/EnseaSH.pdf) ("TP de Synthèse - Ensea in the Shell", C. BARÈS and N. PAPAZOGLOU, ENSEA) are **not** covered by this license: all rights reserved by their authors and ENSEA (see [docs/LICENSE](docs/LICENSE)).
