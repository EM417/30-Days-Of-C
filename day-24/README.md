# Day 24 — Encapsulation and Abstract Data Types

**Phase:** IV — Software Engineering  
**Standard:** C17  
**Estimated time:** 3–4 hours  
**Capstone context:** Inventory Management System

## Learning objectives

By the end of this lesson, you should be able to:

- Explain encapsulation, information hiding, and an abstract data type (ADT).
- Distinguish a public interface from a private implementation.
- Explain why exposing every structure field makes a module harder to maintain.
- Use an opaque structure so callers cannot directly access its fields.
- Define clear ownership and lifetime rules for dynamically allocated objects.
- Build and use a small ADT through a header file and implementation file.

## 1. Encapsulation

A structure groups related data:

```c
struct Product {
    int id;
    char name[50];
    int quantity;
    double price;
};
```

If this complete definition is placed in a public header, every source file that includes it can read and modify its fields:

```c
product.quantity = -500;
product.price = -10.0;
```

The structure does not enforce the rules of the product domain. Any caller can create an invalid state.

**Encapsulation** means grouping data with the operations that manage it and controlling how that data can be accessed or changed. It helps a module protect its invariants.

An invariant is a condition that should remain true for a valid object. Examples:

- A product ID must be positive.
- Quantity must not be negative.
- Price must not be negative.
- A product name must not be empty.

A setter can validate a change before accepting it. This is an introductory form of controlled access; the next sections show stronger information hiding.

## 2. Abstract data types

An **abstract data type (ADT)** is defined by the operations it offers and the behaviour those operations promise, not by the internal data structure used to implement them.

For example, a stack ADT may provide:

- `push`: add an item to the top.
- `pop`: remove and return the top item.
- `peek`: inspect the top item without removing it.
- `is_empty`: report whether it contains any items.

A stack can be implemented with an array or a linked list. The user of the ADT should not need to know which implementation is used.

Keep these terms distinct:

- **ADT:** the behaviour and operations promised to a caller.
- **Data structure:** the concrete arrangement used to implement that behaviour.
- **Interface:** the declarations and documented contracts callers use.
- **Implementation:** the private code and representation that make the interface work.

## 3. Public structure: an intermediate design

The first example places the full structure definition in `product.h`. It is easy to understand and use, but callers can access the fields directly. The implementation file provides functions for controlled operations, but it cannot prevent callers from bypassing them.

Build and run:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic main.c product.c -o public_product
./public_product
```

See `examples/public_structure/`.

## 4. Opaque structures and information hiding

An **opaque structure** is declared in the public header without revealing its fields:

```c
struct Product;
```

This is a forward declaration. It tells the compiler that the type exists, but not its size or internal layout. The implementation file contains the complete definition.

The caller can hold a pointer to the structure and pass it to functions, but cannot write `product->quantity`, because the fields are not visible there.

The interface in `examples/opaque_structure/product.h` exposes creation, destruction, and operations. The implementation owns the representation.

### Ownership and lifetime

The example follows this contract:

1. `product_create` allocates a product and returns its pointer, or `NULL` on failure.
2. The caller owns a successfully created product.
3. The caller must eventually call `product_destroy`.
4. After destruction, the pointer must not be used.
5. A failed creation returns no object to destroy.

These rules are an **ownership contract**. C does not automatically enforce them; programmers must document and follow them.

The example uses `-1` to indicate an invalid setter/getter request and `0.0` as the result for an invalid value request. Sentinel values can be ambiguous when they are also valid domain values. Larger APIs can instead return a status code and write the result through an output parameter.

Build:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic main.c product.c -o opaque_product
./opaque_product
```

## 5. Why implementation independence matters

Suppose a product initially stores its name in a fixed-size character array. Later, the implementation may change to allocate the name dynamically. If callers only use the public functions, the internal representation can change without requiring callers to access new fields.

This is one of the main benefits of information hiding: callers depend on a stable contract rather than internal details.

## 6. File-local helper functions

A function declared with `static` at file scope has internal linkage. Other source files cannot call it by name through the linker.

Use this for implementation details that should not become part of the public API:

```c
static int is_valid_quantity(int quantity)
{
    return quantity >= 0;
}
```

Do not put private helper declarations in a public header unless callers genuinely need them.

## 7. Guided lab: Inventory ADT

The guided lab in `examples/stack_adt/` demonstrates a second opaque ADT. Its public interface offers stack creation, push, pop, peek, size, empty check, and destruction. The implementation uses a fixed-capacity array, but the caller does not see that representation.

Build:

```sh
gcc -std=c17 -Wall -Wextra -Wpedantic main.c stack.c -o stack_demo
./stack_demo
```

Observe that the caller uses only the functions declared in `stack.h`. It never accesses the stack's internal array or count.

## 8. Design contracts before implementation

For each ADT operation, document:

- What the operation does.
- Valid input and preconditions.
- What it returns on success.
- How failure is reported.
- Whether it allocates or releases memory.
- Who owns returned pointers.
- How long returned pointers remain valid.
- Whether duplicate values or identifiers are allowed.
- Whether the structure has a capacity limit.

A clear contract is part of the API. Function declarations alone are not enough.

## 9. Common mistakes

- Exposing all structure fields and then assuming callers will respect invariants.
- Returning an allocated object without documenting who must free it.
- Forgetting to destroy an object on an error path.
- Using a pointer after its object has been destroyed.
- Making implementation helpers public unnecessarily.
- Changing an API without updating its callers and documentation.
- Treating an ADT and its current data structure as the same concept.

## 10. Capstone connection

The Inventory Management System should evolve into modules with clear responsibilities. A possible direction is:

- Product module: product creation, validation, access, and destruction.
- Inventory module: add, find, remove, and count products.
- Storage module: load and save records.
- User-interface module: collect input and display results.

The user-interface module should call the inventory interface rather than directly modifying internal inventory storage. This reduces coupling and makes future changes safer.

## Assessment checklist

You should be able to:

- [ ] Explain encapsulation and information hiding in your own words.
- [ ] Explain the difference between an ADT and a data structure.
- [ ] Identify what a forward declaration does.
- [ ] Explain why an opaque structure restricts direct field access.
- [ ] Describe who owns an object returned by a creation function.
- [ ] Explain why a destroyed object's pointer must not be used.
- [ ] Build and run the public-structure and opaque-structure examples.
- [ ] Build and use the stack ADT through its public interface.
- [ ] Explain the purpose of a file-scope `static` helper.

## Suggested workflow

1. Read the lesson and inspect the public-structure example.
2. Build and run it; identify which fields a caller can modify.
3. Inspect the opaque-structure example and compare its header with its implementation.
4. Build and run both examples.
5. Inspect the stack ADT and trace each operation.
6. Complete the exercises.
7. Start the Day 24 project specification and review your module contracts.

**Important:** Publishing this lesson does not mark Day 24 as practically complete. Practical work and assessment remain pending until you demonstrate the required competencies.

---

## Lesson navigation

[← Day 23](../day-23/README.md) · [Day 25 →](../day-25/README.md)
