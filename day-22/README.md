# Day 22 — Compilation, Linking, and Make

**Phase:** IV — Software Engineering  
**Standard:** C17  
**Estimated time:** 3–4 hours  
**Platform:** Windows with GCC and Make  
**Capstone:** Inventory Management System

## Learning objectives

By the end of this lesson, you should be able to:

1. Explain preprocessing, compilation, assembly, and linking.
2. Compile multiple C source files into one executable.
3. Generate and link object files separately.
4. Understand how headers participate in a multi-file build.
5. Recognize common compiler and linker errors.
6. Use useful GCC warning and debugging flags.
7. Write a basic Makefile with targets and prerequisites.
8. Understand incremental builds and build dependencies.
9. Organize a multi-file project for repeatable builds.

## 1. How C source code becomes an executable

A C compiler toolchain transforms source code into a program the operating system can load and execute. Four major stages are commonly described.

1. **Preprocessing:** handles directives such as `#include` and `#define`.
2. **Compilation:** translates the preprocessed C source into assembly language.
3. **Assembly:** converts assembly language into an object file containing machine code and related information.
4. **Linking:** combines object files and libraries, resolving references between them, to produce an executable.

<text weight="medium">The stages with GCC</text>

```bash
gcc -E main.c -o main.i
gcc -S main.c -o main.s
gcc -c main.c -o main.o
gcc main.o -o main.exe
```

- `-E`: stop after preprocessing.
- `-S`: stop after producing assembly.
- `-c`: compile and assemble without linking.
- `-o`: choose the output file name.

The final command links an object file into an executable. A program that calls library functions may also need the relevant libraries, which GCC normally links automatically for standard C library functions.

## 2. One source file versus multiple source files

Small programs can be written in one source file. Larger programs are divided into modules so that responsibilities and implementations remain manageable.

Example structure:

```text
calculator/
├── main.c
├── math_utils.c
└── math_utils.h
```

**math_utils.h**

```c
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

int add(int a, int b);
int subtract(int a, int b);

#endif
```

**math_utils.c**

```c
#include "math_utils.h"

int add(int a, int b)
{
    return a + b;
}

int subtract(int a, int b)
{
    return a - b;
}
```

**main.c**

```c
#include <stdio.h>
#include "math_utils.h"

int main(void)
{
    printf("Addition: %d\\n", add(10, 5));
    printf("Subtraction: %d\\n", subtract(10, 5));
    return 0;
}
```

Compile the source files together:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c math_utils.c -o calculator.exe
```

Run the executable in the terminal:

```bash
./calculator.exe
```

Expected output:

```text
Addition: 15
Subtraction: 5
```

The header provides declarations. The source file provides definitions. The linker connects the calls in `main.c` to the definitions compiled from `math_utils.c`.

## 3. Separate compilation and object files

Instead of compiling and linking everything in one command, compile each source file independently:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -c main.c -o main.o
gcc -std=c17 -Wall -Wextra -Wpedantic -c math_utils.c -o math_utils.o
gcc main.o math_utils.o -o calculator.exe
```

An object file is an intermediate compiled file. It is not normally a complete executable. It contains machine code and information the linker needs.

Separate compilation is useful in larger projects. If one source file changes, you can rebuild its object file and link the updated objects instead of recompiling every source file.

## 4. Header files and compilation

A header file normally contains declarations, type definitions, macros, and other interfaces shared by source files. It does not automatically provide a function's implementation.

The preprocessor handles an include such as:

```c
#include "math_utils.h"
```

The quotation marks conventionally tell the compiler to search the including file's directory first, then configured include directories. Angle brackets are conventionally used for system or configured library headers:

```c
#include <stdio.h>
```

Header guards prevent the same header from being processed repeatedly within one translation unit:

```c
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

/* declarations */

#endif
```

A translation unit is, broadly, one source file after preprocessing and inclusion of its headers. Each source file is compiled as its own translation unit.

## 5. Common compiler and linker errors

| Error | Typical cause |
|---|---|
| Syntax error | Invalid C syntax |
| Missing header | Header cannot be found |
| Undefined reference | A symbol used by the program cannot be resolved at link time |
| Multiple definition | Conflicting definitions of an externally linked symbol |
| Type conflict | A declaration and definition do not agree |

For example, declaring `int multiply(int, int);` does not implement the function. If a program calls it but no matching definition is linked, the linker reports an unresolved reference.

See `examples/linker_error/` for a deliberately incomplete example. It is expected to fail at the linking stage.

## 6. GCC flags

| Flag | Purpose |
|---|---|
| `-std=c17` | Select the C17 language standard |
| `-Wall` | Enable many useful warnings |
| `-Wextra` | Enable additional warnings |
| `-Wpedantic` | Report issues against the selected standard |
| `-Wconversion` | Warn about potentially problematic conversions |
| `-Wshadow` | Warn when a declaration shadows another |
| `-g` | Include debugging information |
| `-O0` | Disable optimization |
| `-O2` | Enable optimization |
| `-c` | Generate an object file without linking |
| `-o` | Specify output name |
| `-Iinclude` | Add a header search directory |

A useful learning command is:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g
```

Warnings are feedback about possible problems. Understand and fix them rather than automatically suppressing them.

## 7. Make and Makefiles

Typing long build commands repeatedly becomes inconvenient. **Make** is a build automation tool that reads instructions from a file normally named `Makefile`.

A Makefile contains targets, prerequisites, and recipes.

- **Target:** what Make should build, such as an executable or object file.
- **Prerequisite:** a file or target needed to build the target.
- **Recipe:** the shell command Make runs to build it.

Example:

```makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

calculator.exe: main.o math_utils.o
	$(CC) $(CFLAGS) main.o math_utils.o -o calculator.exe

main.o: main.c math_utils.h
	$(CC) $(CFLAGS) -c main.c -o main.o

math_utils.o: math_utils.c math_utils.h
	$(CC) $(CFLAGS) -c math_utils.c -o math_utils.o

.PHONY: clean
clean:
	rm -f *.o calculator.exe
```

**Important:** Each recipe line must begin with a real tab character, not spaces.

Run the default target:

```bash
make
```

Remove generated files:

```bash
make clean
```

Make compares timestamps and prerequisites. If a prerequisite is newer than its target, the target is rebuilt. This is the basis of an incremental build.

## 8. Guided practical lab — modular calculator

Create:

```text
day-22-lab/
├── src/
│   ├── main.c
│   └── math_utils.c
├── include/
│   └── math_utils.h
└── Makefile
```

Use the modular calculator example in `examples/modular_calculator/`.

Compile it manually first:

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -Iinclude src/main.c src/math_utils.c -o calculator.exe
```

Then use the Makefile to automate the build.

Lab verification:

- [ ] The program compiles and runs.
- [ ] Object files are generated separately.
- [ ] The Makefile builds the executable.
- [ ] Changing one source file causes its relevant object to rebuild.
- [ ] `make clean` removes generated files.

## 9. A more maintainable Makefile

As projects grow, keep generated files separate from source files:

```text
calculator/
├── include/
│   └── math_utils.h
├── src/
│   ├── main.c
│   └── math_utils.c
├── build/
└── Makefile
```

A pattern-rule Makefile:

```makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude

TARGET = calculator.exe
BUILD_DIR = build

SOURCES = src/main.c src/math_utils.c
OBJECTS = $(SOURCES:src/%.c=$(BUILD_DIR)/%.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

$(BUILD_DIR)/%.o: src/%.c include/math_utils.h
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)
```

New Make concepts:

| Syntax | Meaning |
|---|---|
| `$@` | Current target name |
| `$<` | First prerequisite |
| `$^` | All prerequisites |
| `%` | Pattern placeholder |
| `.PHONY` | Target is not a real file |
| `-Iinclude` | Add a header search directory |

The pattern rule compiles matching source files. This example lists the shared header as a prerequisite for both object files. That is safe for this small project but may cause unnecessary rebuilds as a project grows. Compiler-generated dependency files (for example, using GCC's `-MMD -MP`) can track the headers each source file actually includes.

On Windows, use Make from an MSYS2 environment where GCC and Make are installed. The example's `mkdir` and `rm` commands are intended for that environment.

## 10. Build troubleshooting

When a build fails:

1. Read the first meaningful error. Later errors may be consequences.
2. Check source syntax and compiler diagnostics.
3. Check that declarations and definitions agree.
4. Confirm that all required source or object files are in the build command.
5. Check header and source paths.
6. Determine whether the failure happened during compilation or linking.

Do not rewrite working code before checking whether the build command simply omitted a required source file.

## 11. Independent exercises

Complete the ten tasks in `exercises/README.md`. Compile, run, and retain your own solutions.

## 12. Capstone connection — Inventory Management System

Prepare the existing modular inventory application for a repeatable build.

Target structure:

```text
inventory-system/
├── include/
│   ├── product.h
│   ├── inventory.h
│   └── storage.h
├── src/
│   ├── main.c
│   ├── product.c
│   ├── inventory.c
│   └── storage.c
├── build/
├── data/
├── Makefile
└── README.md
```

Engineering requirements:

1. Keep declarations in headers and implementations in source files.
2. Compile each source file into an object file.
3. Link object files into one executable.
4. Use consistent compiler warning flags.
5. Automate the build with Make.
6. Keep generated files in `build/`.
7. Provide a clean target.
8. Avoid unnecessary rebuilds when one module changes.

The deliverable is a Makefile that builds the modular inventory application. This day focuses on the build workflow, not redesigning the application.

## 13. Assessment checklist

- [ ] Explain preprocessing, compilation, assembly, and linking.
- [ ] Explain the purpose of an object file.
- [ ] Compile multiple C files together.
- [ ] Compile source files separately using `-c`.
- [ ] Link object files into an executable.
- [ ] Explain why a header declaration is not a function implementation.
- [ ] Identify an undefined-reference linker error.
- [ ] Use GCC warning flags.
- [ ] Write a Makefile with targets and prerequisites.
- [ ] Explain incremental builds.
- [ ] Build and clean a multi-file project using Make.

## Completion policy

Publishing this lesson does not mark Day 22 as completed. Practical work, exercises, and assessment remain pending until demonstrated.

---

## Lesson navigation

[← Day 21](../day-21/README.md) · [Day 23 →](../day-23/README.md)
