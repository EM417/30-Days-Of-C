# Inspecting the compilation stages

Run these commands from this directory with GCC installed:

```bash
gcc -E main.c -o main.i
gcc -S main.c -o main.s
gcc -c main.c -o main.o
gcc main.o -o stages.exe
```

- `main.i` is preprocessed source.
- `main.s` is assembly output.
- `main.o` is an object file.
- `stages.exe` is the linked executable.

The exact contents and assembly syntax depend on the compiler and target platform.
