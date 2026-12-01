# Mini-Bash 🐚

A simplified Unix shell written in C, built as a systems programming assignment at Shenkar College.

It reads commands in a loop, parses them into arguments, runs built-in commands directly and launches external programs as child processes using Unix system calls.

## Features

- **Interactive prompt** – `mini_bash>` loop; exits on `exit` or `Ctrl+D`.
- **Command parsing** – splits input on spaces, tabs and commas into an `argv`-style array (up to 100 arguments).
- **Built-in commands**
  - `cd <dir>` – changes the working directory with `chdir()`.
  - `exit` – terminates the shell.
- **Executable lookup** – searches for the command in the user's `$HOME` directory first, then in `/bin`, and checks it is executable with `access(..., X_OK)`.
- **Process management** – runs external commands with `fork()` + `execv()`; the parent waits with `wait()` and reports the child's exit code (`WIFEXITED` / `WEXITSTATUS`).
- **Error handling** – prints `[cmd]: Unknown Command` for unknown commands and reports `fork` / `execv` / `cd` failures with `perror`.

## Build & Run

```bash
gcc -Wall -o mini_bash mini_bash.c
./mini_bash
```

## Example

```text
mini_bash> ls -l
...
Command executed successfully, exit code: 0
mini_bash> cd /tmp
mini_bash> foo
[foo]: Unknown Command
mini_bash> exit
```

## Concepts Practiced

Unix process model (`fork`, `execv`, `wait`), string tokenizing in C (`strtok`), environment variables (`getenv`), file permissions (`access`) and defensive error handling.

A design document (`design document.docx`) describing the implementation is included in the repository.
