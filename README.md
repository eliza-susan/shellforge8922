 ShellForge – A Unix-Style Shell from Scratch in C

ShellForge is a Unix-style command-line shell developed in C as part of a Systems Programming and Operating Systems learning project. The project demonstrates how modern shells use Linux system calls such as `fork()`, `exec()`, `wait()`, `pipe()`, `dup2()`, and signal handling to execute commands.

---

## Features

### Implemented

- Interactive shell prompt
- Command parsing
- Tokenizer (Lexer)
- Abstract Syntax Tree (AST)
- External command execution
- Built-in commands
  - `cd`
  - `pwd`
  - `exit`
- Multiple command pipelines
- Input redirection (`<`)
- Output redirection (`>`)
- Append redirection (`>>`)
- Background execution (`&`)
- Job management framework
- Process creation using `fork()`
- Program execution using `execvp()`
- Parent-child synchronization using `waitpid()`

---

## Project Structure

```
ShellForge/
│
├── Makefile
├── Dockerfile
├── README.md
│
├── src/
│   ├── main.c
│   ├── lexer.c
│   ├── parse.c
│   ├── ast.c
│   ├── exec.c
│   ├── builtin.c
│   ├── job.c
│   ├── path.c
│   └── vec.c
│
├── include/
│   ├── lexer.h
│   ├── ast.h
│   ├── builtin.h
│   ├── job.h
│   └── path.h
│
└── docs/
```

---

## Build

Compile the project using Make.

```bash
make
```
