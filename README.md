# Egg shell
A minimal Unix-like shell written in C.
Built from scratch to explore process management, system calls,
and how real shells work internally.

---
## Features
- Built-in commands:
  - help
  - exit
  - cd
  - ls (custom implementation)
- External command execution via execvp
- Basic process handling (fork, wait)
- Simple argument parsing

## Build
`clang -o egg-shell egg-shell.c`

## Usage
`./egg-shell`

## Help
`help`

## Example usage
```
┌─[woahuh@parrot]─[~]
└──╼ $./egg-shell
egg-shell> echo hi
hi 
egg-shell> help

Egg Shell.

Basic commands:
help     : show this help message
exit     : exit shell
echo     : print text
pwd      : print current directory
cd       : change current directory
ls       : list all files in a directory
clear    : clear the terminal

Run external programs:
- ./program : run a file in the current directory
- command   : run system programs (e.g. ls, cat, python)

egg-shell> exit
Goodbye!
```

## Limitations

- No piping (|)
- No input/output redirection
- Minimal error handling
- Not POSIX-compliant
