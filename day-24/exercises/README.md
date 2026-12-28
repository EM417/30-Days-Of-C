# Day 24 Exercises — Encapsulation and ADTs

Complete these exercises after studying the lesson. Write and compile your own code; do not only describe the solution.

## A. Understanding

1. Explain encapsulation in your own words. Give one example of an invalid state that a module should prevent.
2. Explain the difference between an ADT and a data structure. Use a stack as your example.
3. What does the declaration `struct Product;` tell the compiler? What does it not tell the compiler?
4. Explain why a caller cannot access fields of an opaque structure.
5. Explain the ownership contract for an object returned by a creation function.

## B. Implementation

6. Modify the public-structure product example to add a setter for price. Reject negative prices and test both valid and invalid inputs.
7. Extend the opaque product ADT with a function that returns the product ID through an output parameter.
8. Add a function to the stack ADT that reports whether it is full. Decide how the interface should behave when passed a null pointer.
9. Add a `stack_clear` operation that removes all elements without destroying the stack. Document what it does to the size.
10. Write a queue ADT with an opaque structure. Its public interface should support create, enqueue, dequeue, peek, is_empty, and destroy.

## C. Design and analysis

11. Imagine the stack implementation changes from an array to a linked list. Which caller code should need to change if the ADT is properly encapsulated? Explain why.
12. Design an Inventory ADT interface with operations to add a product, find a product by ID, remove a product, count products, and destroy the inventory. For every operation, document inputs, return behaviour, and ownership rules.

## Completion criteria

- Compile your modified examples with C17 warnings enabled.
- Test valid inputs, invalid inputs, empty structures, and capacity limits.
- Check allocation-failure paths where practical.
- Explain the ownership and lifetime of every dynamically allocated object.
- Be prepared to explain how the interface hides implementation details.
