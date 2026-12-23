# Contributing

## Coding standard
- C11, must compile clean with `-Wall -Wextra -Wpedantic -Wshadow`.
- Names: `module_verb_noun()` (e.g. `sudoku_set`), types `CamelCase`,
  constants/macros `UPPER_SNAKE`. Every header has include guards.
- No mutable globals. State lives in structs passed by pointer.
- Every function that can fail returns a status enum, never a magic int.
- Check every pointer argument and every `malloc`/`calloc` result.
- Ownership: whoever calls `*_create` / `*_clone` calls `*_destroy`.
  Document this in the header comment of each function.
- Functions: one job, ~40 lines max. Comment *why*, not *what*.
- Headers in `include/` are the contract. Don't reach into another
  module's `.c` file or private structs.

## Module ownership
Edit only your own files. Need a change in someone else's API?
Open an issue/PR tagged `interface`, Member 1 reviews it.

## Git workflow
- `main`: always builds and passes `make test`. No direct pushes.
- `dev`: integration branch. Branch from `dev`:
  `feature/<module>-<topic>`, `fix/<module>-<topic>`.
- Small PRs (<300 lines), at least 1 reviewer who is NOT the author.
  Rotate reviewers so everyone reads other modules.
- PR checklist: builds with zero warnings, tests added/updated,
  header comments updated, no stray files.
- Merge `dev` into `main` at the end of each weekly milestone and tag it
  (`v0.1`, `v0.2`, ...).

## Commit messages
`<module>: <imperative summary>` (max 72 chars), e.g.
`core: add sudoku_clone with mask copy`
`validator: report conflicting cells`
Body (optional): what and why.

## Tests
Every new function gets a unit test in `tests/unit/`.
Solver output must always be checked with `validator_is_solved()`.