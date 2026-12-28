# Inventory Management System — Architecture Guide

## Architectural objective

Separate user interaction, business rules, persistence, and calculations so each component can be understood, tested, and changed with limited impact on the others.

## Logical view

```text
                 +----------------------+
                 | Application Interface|
                 |        main.c        |
                 +----------+-----------+
                            |
                 +----------v-----------+
                 |   Inventory Service  |
                 |      inventory.c     |
                 +----+-----------+-----+
                      |           |
             +--------v--+   +----v---------+
             |  Product  |   |   Storage    |
             |  Module   |   |    Module    |
             +-----------+   +--------------+
                      |
               +------v-------+
               |  Statistics  |
               |    Module    |
               +--------------+

       Shared domain definitions and contracts
              product.h / inventory.h
```

The diagram is a logical guide. The final source dependencies should be chosen carefully to avoid circular dependencies. For example, statistics may consume a read-only view of inventory data rather than being called from the product module.

## Component responsibilities

### Application interface — `main.c`
- Displays menu options.
- Reads user choices through the input module.
- Calls inventory service functions.
- Converts operation results into user-facing messages.
- Does not implement duplicate checking, persistence parsing, or product validation itself.

### Input module — `input.c`
- Reads complete lines.
- Detects input that exceeds the destination buffer.
- Converts numbers using checked conversion routines.
- Reports invalid input without leaving unread characters to corrupt the next prompt.

### Product module — `product.c`
- Validates product invariants.
- Provides product-level construction or update helpers.
- Ensures fixed-size strings are terminated within their capacities before string operations.

### Inventory service — `inventory.c`
- Owns or coordinates the collection of products.
- Enforces unique IDs.
- Implements add, find, update, delete, list, and sort.
- Defines collection capacity and ownership rules.

### Storage module — `storage.c`
- Serializes and deserializes product records.
- Checks open, read, write, and close outcomes.
- Validates loaded records and duplicate IDs.
- Distinguishes missing initial data from malformed data and I/O errors.

### Statistics module — `statistics.c`
- Calculates product count, total quantity, low-stock count, and inventory valuation.
- Defines behaviour for empty inventory and numeric overflow.
- Does not mutate product records.

## Interface principles

- Headers expose only what callers need.
- Functions should return explicit status values where an operation can fail.
- Use `const` for data that a function must not modify.
- Document pointer validity, ownership, and lifetime.
- Avoid exposing internal collection representation unless callers genuinely need it.
- Keep one authoritative implementation of each business rule.

## Data flow example: registering a product

1. `main.c` requests input.
2. `input.c` reads and converts each field.
3. `product.c` validates product-level invariants.
4. `inventory.c` checks ID uniqueness and available capacity.
5. The inventory service commits the new record only after validation succeeds.
6. The interface reports the result.
7. Persistence is updated according to the application's documented save policy.

## Error boundaries

Every module should define how it reports failure. Avoid ambiguous return values that conflate “not found”, “invalid input”, “out of memory”, and “I/O error”. The interface can translate explicit status codes into messages while lower-level modules retain technical detail.

## Architecture review questions

- Is each business rule implemented in one place?
- Can product validation be tested without starting the menu?
- Can storage be tested without interactive input?
- Is ownership unambiguous?
- Can a failed load leave the inventory in a partially initialized state?
- Does the application report a failed save honestly?
- Are module dependencies acyclic and understandable?
