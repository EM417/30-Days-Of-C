# Capstone Documentation Checklist

Use this checklist when preparing the final project. Mark an item complete only when the document or evidence exists and reflects the actual implementation.

## Repository README
- [ ] Project purpose and problem statement.
- [ ] Implemented feature list.
- [ ] Supported operating system/compiler.
- [ ] Prerequisites and build instructions.
- [ ] Run instructions.
- [ ] Example usage or screenshots/terminal transcript.
- [ ] Test command and test summary.
- [ ] Known limitations.

## Architecture documentation
- [ ] Module diagram.
- [ ] Responsibilities of each module.
- [ ] Public interfaces and important data types.
- [ ] Data flow for add, update, delete, and load/save.
- [ ] Ownership and cleanup rules.
- [ ] Error-handling strategy.

## User guide
- [ ] Menu options explained.
- [ ] Input formats and valid ranges.
- [ ] How to add, find, update, and delete products.
- [ ] How persistence works.
- [ ] Meaning of statistics and low-stock threshold.
- [ ] Common error messages explained.

## Technical documentation
- [ ] Product schema and field limits.
- [ ] Collection representation and capacity policy.
- [ ] Persistence format and versioning.
- [ ] Validation rules.
- [ ] Status/error codes.
- [ ] Build configuration and compiler flags.
- [ ] Dependencies and portability notes.

## Test report
- [ ] Environment and compiler version.
- [ ] Unit test cases and results.
- [ ] Boundary and invalid-input tests.
- [ ] Integration workflow results.
- [ ] Persistence/restart results.
- [ ] Memory-safety tool results, where supported.
- [ ] Defects found and their resolution status.
- [ ] Tests not run and reasons.

## Limitations and future work
- [ ] Current constraints stated honestly.
- [ ] Known defects or unimplemented features listed.
- [ ] Security and data-integrity limitations documented.
- [ ] Prioritized next steps with rationale.

## Final evidence
- [ ] Clean build succeeds.
- [ ] Demonstration workflow is repeatable.
- [ ] Data survives restart.
- [ ] Invalid input is handled.
- [ ] No known leaks or invalid accesses in tested paths.
- [ ] Documentation matches the code.
