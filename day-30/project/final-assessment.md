# Day 30 — Capstone Final Assessment

This rubric evaluates the working Inventory Management System, not merely the published learning materials. Record evidence for each criterion. Do not mark an item complete based on intention alone.

## Assessment rubric

| Area | Evidence required | Pass condition |
|---|---|---|
| Product model | Product structure and validation tests | Required fields and invariants are enforced |
| Inventory operations | Add, list, find, update, delete | Operations behave correctly, including invalid cases |
| Input handling | Boundary and malformed-input tests | Invalid input is rejected without corrupting later input |
| Persistence | Save, restart, reload demonstration | Valid changes survive restart; failures are reported |
| Architecture | Source tree and module interfaces | Responsibilities are separated and understandable |
| Memory safety | Ownership notes and sanitizer/test evidence | Resources are released; no known invalid access in tested paths |
| Error handling | Failure-path tests | Errors are distinguished and communicated |
| Statistics | Calculation tests | Results are correct for normal and empty inventory |
| Build | Clean build from documented instructions | Reproducible build with warnings enabled |
| Documentation | README and supporting documents | Instructions and claims match actual behaviour |

## Required demonstration

- [ ] Build from a clean state.
- [ ] Start the application.
- [ ] Register at least three products.
- [ ] Display all products.
- [ ] Search by ID.
- [ ] Update a product.
- [ ] Delete a product.
- [ ] Display statistics.
- [ ] Save and exit.
- [ ] Restart and verify persisted records.
- [ ] Demonstrate at least one rejected invalid input.

## Review questions

1. Why are business rules not all placed in `main.c`?
2. Which module owns the product collection?
3. What happens if memory allocation fails?
4. How does the program distinguish a missing data file from a corrupt one?
5. How are duplicate IDs prevented during both normal insertion and loading?
6. What happens if a write fails?
7. How are fixed-size strings validated before use?
8. What are the time complexities of the chosen search and sort operations?
9. Which tests provide evidence for memory safety?
10. What limitations remain, and why?

## Completion decision

Record one of the following:

- **Pass:** required workflows work, tests and documentation provide evidence, and no critical known defect remains.
- **Pass with conditions:** core workflows work, but specific non-critical issues and follow-up actions are documented.
- **Not yet passed:** one or more core workflows, safety requirements, persistence behaviour, or evidence requirements are missing.

A failed assessment is useful engineering feedback. Fix the defects, rerun relevant regression tests, and reassess. The 30-day lesson publication milestone and the capstone completion milestone are separate.
