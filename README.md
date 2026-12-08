# Linux Shell in C

A custom command-line shell implemented in C.

```text
=====================================
   Welcome to myShell
   Type 'help' for commands, 'exit' or Ctrl+D to quit
=====================================
$ echo hello world > notes.txt
$ echo second line >> notes.txt
$ wc -l notes.txt
2
$ ls | wc -l
7
$ exit
Logout successful.
```

The project demonstrates core operating-system and systems-programming concepts such as process creation, command execution, pipes, file redirection, file operations, and dynamic memory management.

## Features

- Interactive command-line prompt
- Execute external Linux commands
- Process creation using `fork()`
- Command execution using `execvp()`
- Pipe support using `|`
- Output redirection using `>`
- Append redirection using `>>`
- Current working directory display
- Custom built-in commands
- File manipulation
- Dynamic command parsing

## Built-in Commands

The shell includes support for commands such as:

- `cd` – Change the current working directory
- `echo` – Print text to the terminal
- `cp` – Copy files
- `mv` – Move or rename files
- `delete` – Delete files
- `read` – Display file contents
- `wc -l` – Count lines in a file
- `wc -w` – Count words in a file
- `exit` – Exit the shell

## Pipes

The shell supports piping between commands.

Example:

```bash
ls | wc -l
```

Output redirection:

```bash
ls > files.txt
echo hello >> files.txt
```

## Build and run

You need `gcc` and `make` on Linux.

```bash
make            # cleans, builds and starts the shell
```

Build only:

```bash
make myShell
./myShell
```

Check for memory leaks (needs `valgrind`):

```bash
make leak
```

Remove the compiled files:

```bash
make clean
```

## Project structure

| File | What it does |
|---|---|
| `myShell.c`, `myShell.h` | The main loop: the prompt, reading a line, and running it |
| `myFunction.c`, `myFunction.h` | The built-in commands, the command parsing, pipes and redirection |
| `makefile` | Build, run and memory-check targets |

## Author

**Adi Sasportas**
