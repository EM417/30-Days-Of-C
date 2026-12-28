# Day 1 — Introduction to C and Program Execution

**Programme:** 30 Days of C  
**Language standard:** C17  
**Environment:** Windows  
**Estimated duration:** 3–4 hours  
**Status:** Material published; learner completion pending

## Central objective

Understand how a C program is written, translated, compiled, executed, and debugged.

## Learning objectives

By the end of Day 1, you should be able to:

- Explain the difference between an algorithm, a program, and a programming language.
- Describe what C is and why we are learning it.
- Explain the roles of source code, a compiler, object code, machine code, and an executable.
- Describe the four major stages of a typical GCC compilation pipeline.
- Identify the major components of a basic C program.
- Compile and execute a simple C program using GCC on Windows.
- Recognise a basic syntax error and explain how to investigate it.

---

# Part 1 — Understanding programming

## 1.1 What is a computer program?

A computer program is a collection of instructions that tells a computer how to perform specific tasks.

Consider a simple problem: calculate the total value of products in an inventory.

The computer needs instructions:

1. Receive the product price.
2. Receive the available quantity.
3. Multiply the price by the quantity.
4. Display the result.

This is the beginning of computational problem-solving.

## 1.2 What is an algorithm?

An algorithm is a finite, ordered sequence of steps designed to solve a problem.

For example:

```text
START

    price = 100
    quantity = 5

    total = price * quantity

    DISPLAY total

END
```

Expected result:

```text
500
```

This describes a solution without using C syntax. We should understand the problem before deciding how to program its solution.

## 1.3 What is a programming language?

A programming language provides rules and syntax for expressing instructions that can be translated into executable operations.

Examples include C, C++, Java, Python, JavaScript, and Rust.

Our focus in this programme is C.

---

# Part 2 — Understanding the C language

## 2.1 What is C?

C is a general-purpose, procedural programming language developed by Dennis Ritchie at Bell Labs in the early 1970s.

It is widely used in operating systems, embedded systems, device drivers, compilers, database engines, and performance-critical software.

## 2.2 Why are we learning C?

Our objective is not simply to learn another programming language. C will give us practical experience with fundamental engineering concepts:

| Concept | Why it matters |
|---|---|
| Compilation | How source code becomes executable |
| Memory | How programs use computer memory |
| Pointers | How programs work with memory addresses |
| Data structures | How information is organised |
| Functions | How software is divided into reusable units |
| File handling | How programs preserve information |
| Modular design | How larger applications are structured |

These concepts will become important when we eventually build our own compiler and programming language.

## 2.3 C language standards

Programming languages evolve through standards. For this programme, we will use **C17**, a standardised revision of the C language.

We will use this standard consistently throughout the programme.

---

# Part 3 — How a computer executes C programs

This is one of the most important sections of Day 1.

## 3.1 Source code

Source code is the human-readable program written in a programming language.

Example:

```c
printf("Hello, World!\n");
```

A processor does not directly execute this C statement. It must first be translated into machine instructions.

## 3.2 What is a compiler?

A compiler is software that translates a program from one language or representation into another.

In our case, GCC will translate C source code into an executable program.

## 3.3 The compilation stages

A typical GCC compilation pipeline contains four major stages.

### Stage 1 — Preprocessing

Processes directives such as:

```c
#include <stdio.h>
#define MAX_PRODUCTS 100
```

It expands macros and processes included headers.

### Stage 2 — Compilation

Translates preprocessed C code into assembly language, while performing syntax and semantic checks and potentially optimisations.

### Stage 3 — Assembly

Converts assembly instructions into machine-code object files.

### Stage 4 — Linking

Combines object files and required libraries to produce the executable.

The simplified flow:

```text
main.c
  |
  v
Preprocessor
  |
  v
Compiler
  |
  v
Assembler
  |
  v
Object file
  |
  v
Linker
  |
  v
main.exe
```

## 3.4 What is machine code?

Machine code consists of instructions encoded in a format that a processor can execute. Unlike C source code, machine code is specific to a processor's instruction set and execution environment.

## 3.5 What is an executable?

An executable is a file that the operating system can load and run as a program.

On our Windows environment, we will produce `.exe` files.

---

# Part 4 — Understanding the structure of a C program

Now examine our first complete C program:

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, World!\n");

    return 0;
}
```

We need to understand every component.

## 4.1 Header files

```c
#include <stdio.h>
```

This is a preprocessor directive. `stdio.h` provides declarations for standard input/output functions, including `printf()` and `scanf()`.

We will study header files in greater depth later.

## 4.2 The main function

```c
int main(void)
```

This defines the main function, the entry point of a hosted C program.

- `int`: the function returns an integer.
- `main`: the function's name.
- `void`: it takes no parameters.

## 4.3 Curly braces

```c
{
    printf("Hello, World!\n");
}
```

Curly braces define a block of code. Here, they define the body of the `main()` function.

## 4.4 The printf function

```c
printf("Hello, World!\n");
```

`printf()` displays formatted output. The text inside quotation marks is a string literal. `\n` represents a newline.

## 4.5 The return statement

```c
return 0;
```

This terminates `main()` and returns a status value to the operating system.

Conventionally, zero indicates successful execution. A nonzero value generally indicates an unsuccessful or exceptional termination.

## 4.6 The semicolon

```c
printf("Hello, World!\n");
return 0;
```

The semicolon terminates each statement. Forgetting a semicolon is a common syntax error.

---

# Part 5 — Understanding errors

Programming is not simply writing code that works. It also involves understanding why code fails.

## 5.1 Syntax errors

These occur when code violates the language's grammatical rules.

Example:

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, World!\n")

    return 0;
}
```

The semicolon after `printf()` is missing. GCC will report an error.

## 5.2 Compilation errors

These occur when the compiler cannot successfully translate the program. They can result from syntax problems, undeclared identifiers, incompatible types, and other issues.

## 5.3 Runtime errors

These occur while a program is executing. For example, a program might attempt an invalid memory access.

We will explore runtime errors and memory safety in much greater depth in later phases.

## 5.4 Debugging

Debugging is the process of identifying, understanding, and correcting defects in software.

Our initial debugging process:

1. Reproduce the problem.
2. Read the compiler or runtime message.
3. Identify the relevant code.
4. Determine the cause.
5. Correct the problem.
6. Run the program again.

---

# Part 6 — Practical laboratory

## 6.1 Development environment

Our initial Windows development environment:

| Tool | Purpose |
|---|---|
| Windows | Operating system |
| VS Code | Code editor |
| GCC | C compiler |
| MSYS2 / MinGW-w64 | Windows GCC toolchain |
| PowerShell | Command-line interface |
| Git | Version control |
| GitHub | Project hosting |

We will configure these tools together rather than assume they are already installed correctly.

## 6.2 Create your first project

Our initial directory:

```text
30-days-of-c/
└── day-01/
    ├── README.md
    ├── examples/
    │   └── hello_world.c
    ├── exercises/
    │   └── README.md
    └── project/
        └── README.md
```

## 6.3 Write your first program

Create `examples/hello_world.c`:

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, World!\n");

    return 0;
}
```

## 6.4 Compile the program

Open PowerShell in the directory containing `hello_world.c` and execute:

```powershell
gcc hello_world.c -o hello_world.exe
```

This tells GCC:

- `gcc`: invoke the compiler.
- `hello_world.c`: use this source file.
- `-o hello_world.exe`: name the resulting executable.

## 6.5 Execute the program

```powershell
.\hello_world.exe
```

Expected output:

```text
Hello, World!
```

## 6.6 Experiment with output

Modify the program:

```c
#include <stdio.h>

int main(void)
{
    printf("Welcome to C Programming!\n");
    printf("This is Day 1.\n");
    printf("We are building our first program.\n");

    return 0;
}
```

Observe the output. Then remove one semicolon deliberately, compile again, and examine the error. This is your first debugging experiment.

---

# Part 7 — Independent exercises

These exercises are designed to establish understanding rather than test memorisation.

## Exercise 1 — Conceptual understanding

Explain in your own words:

1. What is programming?
2. What is an algorithm?
3. What is a programming language?
4. What is C?
5. What is a compiler?

## Exercise 2 — Compilation

Explain the difference between:

1. Source code.
2. Object code.
3. Machine code.
4. Executable files.

## Exercise 3 — Program structure

Study this program:

```c
#include <stdio.h>

int main(void)
{
    printf("My first C program\n");

    return 0;
}
```

Identify:

- The preprocessor directive.
- The function declaration.
- The function body.
- The output statement.
- The return statement.

## Exercise 4 — Error identification

Find the problem:

```c
#include <stdio.h>

int main(void)
{
    printf("Learning C")

    return 0;
}
```

Explain why the problem occurs.

## Exercise 5 — Independent implementation

Write a C program that displays:

```text
My name is [Your Name].
I am learning the C programming language.
My goal is to build software systems.
```

Write the program yourself without copying the previous example.

---

# Part 8 — Day 1 assessment

Before completing Day 1, you should be able to demonstrate the following competencies:

- [ ] Explain the difference between an algorithm and a program.
- [ ] Explain what C is and why we use it.
- [ ] Describe the four major compilation stages.
- [ ] Explain the purpose of GCC.
- [ ] Identify the components of a basic C program.
- [ ] Explain the purpose of `main()`, `printf()`, and `return 0`.
- [ ] Compile a C source file into a Windows executable.
- [ ] Run the executable successfully.
- [ ] Identify and correct a basic syntax error.
- [ ] Write a simple C program independently.

## Completion criteria

Day 1 is complete when you can independently:

- Explain the basic C compilation pipeline.
- Write a valid C program.
- Compile it using GCC.
- Execute the resulting program.
- Diagnose and fix a simple syntax error.
- Explain the purpose of each major component in your program.

**Expected outcome:** You have your first working C program and understand how it becomes an executable.

---

# Part 9 — GitHub deliverables

At the end of Day 1, the repository contains:

| File | Purpose |
|---|---|
| `README.md` | Day 1 learning documentation |
| `examples/hello_world.c` | First working C program |
| `exercises/README.md` | Exercise statements and learning notes |
| `project/README.md` | Initial connection to the Inventory Management System |

The main repository also maintains a progress record.

We will only mark the day complete after reviewing the code, documentation, and exercises.

---

## Teaching boundary

We will not rush into variables or data types just because we could fit them into today's session. Those belong to Day 2.

Day 1 establishes the foundation properly.

**The goal is understanding, not merely finishing a checklist.**

---

## Lesson navigation

[Programme roadmap](../curriculum/30-day-roadmap.md) · [Day 2 →](../day-02/README.md)
