# 30-Day C Engineering Roadmap

**Standard:** C17  
**Environment:** Windows initially  
**Daily commitment:** Approximately 3–4 hours  
**Capstone:** Inventory Management System

## Phase I — C foundations (Days 1–6)

| Day | Topics | Application |
|---|---|---|
| 1 | Introduction to programming and C; source code; compilation and execution; first C program | Write, compile, and run a first program |
| 2 | Variables, constants, and data types | Represent product attributes |
| 3 | Operators and expressions | Calculate product and inventory values |
| 4 | Input/output and format specifiers | Accept product information |
| 5 | Conditional statements and logical operators | Validate operations |
| 6 | Loops and iteration | Process multiple products |

**Milestone 1:** A basic inventory program that accepts, processes, and displays product information.

## Phase II — Data organisation and logic (Days 7–12)

| Day | Topics | Application |
|---|---|---|
| 7 | Functions, parameters, and return values | Build reusable operations |
| 8 | Arrays | Store multiple product records |
| 9 | Strings and character manipulation | Work with product names and identifiers |
| 10 | Structures, enumerations, and unions | Model structured records |
| 11 | Pointers and memory addresses | Access and manipulate records |
| 12 | Searching, sorting, and algorithmic thinking | Find and order products |

**Milestone 2:** A structured inventory application with reusable functions.

## Phase III — Memory and data structures (Days 13–18)

| Day | Topics | Application |
|---|---|---|
| 13 | Pointer arithmetic and pointer-array relationships | Navigate contiguous data |
| 14 | Dynamic memory allocation | Allocate storage at runtime |
| 15 | Stack, heap, ownership, and memory safety | Manage memory responsibly |
| 16 | Recursion and algorithmic problem solving | Implement recursive solutions |
| 17 | Linked lists, stacks, and queues | Implement alternative data structures |
| 18 | Hash tables and efficient lookup | Improve search operations |

**Milestone 3:** Dynamic storage and alternative data structures. Trees are an optional extension if time permits.

## Phase IV — Software engineering (Days 19–24)

| Day | Topics | Application |
|---|---|---|
| 19 | Header/source files and preprocessor | Split code into modules |
| 20 | File I/O and persistence | Save and load inventory data |
| 21 | Error handling and defensive programming | Handle invalid operations and failures |
| 22 | Compilation, linking, and Make | Build a multi-file application |
| 23 | Debugging, assertions, and sanitizers | Find defects and memory errors |
| 24 | Encapsulation and abstract data types | Define controlled module interfaces |

**Milestone 4:** A modular application with persistent records.

## Phase V — Applied C engineering (Days 25–30)

| Day | Topics | Application |
|---|---|---|
| 25 | Binary files and serialization | Explore compact data storage |
| 26 | Algorithmic complexity and performance | Evaluate implementation trade-offs |
| 27 | Date/time and statistical computations | Add useful inventory calculations |
| 28 | C standard library and advanced interfaces | Use relevant standard facilities |
| 29 | Integration, testing, and memory safety | Validate the complete application |
| 30 | Capstone completion and documentation | Deliver the Inventory Management System |

**Milestone 5:** A tested, documented, modular Inventory Management System.

## Daily learning allocation

| Activity | Time |
|---|---:|
| Concepts and explanations | 40 minutes |
| Guided implementation | 60 minutes |
| Deeper exploration | 35 minutes |
| Independent exercises | 45 minutes |
| Project engineering | 30 minutes |
| Review and documentation | 10 minutes |

The allocation is a guide, not a reason to rush. Understanding takes priority.

## Environment and tools

- Visual Studio Code
- GCC through MinGW-w64 / MSYS2
- GDB
- Make
- Git and GitHub
- AddressSanitizer and UndefinedBehaviorSanitizer where supported by the selected toolchain

Windows is the initial environment. Linux and Linux-specific workflows will be introduced later rather than added as a distraction during the first 30 days.

## Later extensions

After this programme, possible extensions include Linux and operating-system fundamentals, processes and threads, concurrency, advanced memory management, profiling, systems programming, compiler construction, virtual-machine engineering, and language design.
