# Day 23 Project — Debug and Verify the Inventory System

## Objective

Apply a repeatable debugging and runtime-checking workflow to the modular Inventory Management System.

## Requirements

1. Build a debugging configuration with `-g -O0`.
2. Enable compiler warnings.
3. Use GDB to investigate at least one defect.
4. Add assertions for suitable internal invariants.
5. Run AddressSanitizer where supported.
6. Run UndefinedBehaviorSanitizer where supported.
7. Record the defect, root cause, correction, and verification.

## Suggested workflow

### Task 1 — Establish a baseline

Build and run the current application. Record its expected behaviour and any existing warnings.

### Task 2 — Debug a logical defect

Introduce or locate a safe-to-reproduce logical defect. Set a breakpoint, inspect variables, trace the relevant function, and identify the root cause.

### Task 3 — Add assertions

Identify internal invariants that should always hold. Add assertions at appropriate boundaries. Do not use assertions as a replacement for validating user input.

### Task 4 — Run memory checks

Build with AddressSanitizer and investigate any report. Correct the underlying defect, then rerun.

### Task 5 — Run undefined-behaviour checks

Build with UndefinedBehaviorSanitizer and investigate any report. Correct the underlying defect, then rerun.

### Task 6 — Document findings

For each defect, record:
- Observed behaviour.
- Expected behaviour.
- Root cause.
- Diagnostic evidence.
- Code correction.
- Verification result.

## Acceptance criteria

- [ ] Debug build includes symbols.
- [ ] GDB is used to inspect a real execution path.
- [ ] At least one logical defect is diagnosed and corrected.
- [ ] Assertions protect meaningful internal invariants.
- [ ] Sanitizer checks are attempted with a supported toolchain.
- [ ] Defects are corrected rather than merely suppressed.
- [ ] Findings are documented.

## Deliverables

1. Updated source code.
2. Debugging/build instructions.
3. Defect investigation notes.
4. Verification results.

**Completion note:** Publishing this project brief does not mean the practical debugging work has been completed.
