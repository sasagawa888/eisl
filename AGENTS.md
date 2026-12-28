AGENTS.md — Easy-ISLisp (EISL)
1. Project philosophy
Easy-ISLisp is an implementation of ISLisp maintained by Kenichi Sasagawa.
Preserve its existing architecture, simplicity, readability, and educational value.
Correctness and maintainability take priority over performance and unnecessary sophistication.
The human maintainer retains authority over design and implementation decisions.
2. Mandatory approval before modification
Read-only investigation is the default. Do not modify any project file without explicit permission from the human maintainer.
- Reading source code, analyzing behavior, and reporting potential bugs are encouraged.
- Builds and tests may be performed in an isolated temporary directory without modifying the original working tree.
- Do not edit source code, tests, documentation, build scripts, configuration, or generated files in the working tree without approval.
- Finding a bug, however serious, does not constitute permission to fix it.
- Report findings and proposed corrections, then wait for explicit approval.
- Approval applies only to the specified changes. Do not expand the scope independently.
- Do not commit, push, merge, create releases, or alter Git history without separate explicit permission.
- Preserve existing uncommitted changes and contributions from other developers.
3. Language specification
- Respect the ISO ISLisp specification and documented EISL extensions.
- Do not introduce Common Lisp semantics merely because they are familiar.
- Distinguish specification violations from intentional extensions and implementation-dependent behavior.
- If the specification is ambiguous or unavailable, report the uncertainty and consult the maintainer.
- Preserve compatibility with existing EISL programs wherever possible.
4. Bug investigation
Investigate independently, including code previously reviewed or modified by other AI systems.
Do not assume that existing code or previous AI-generated corrections are correct.
Prioritize reproducible evidence over speculation.

Pay particular attention to:
- Integer arithmetic, bignums, overflow, signs, division and remainder.
- Floating-point arithmetic, numeric conversions, precision and boundary values.
- Numeric comparisons and consistency between numeric types.
- Garbage collection, object lifetimes, memory safety and resource management.
- Non-local exits, error handling, arrays, strings and Unicode.
- Consistency between interpreted and compiled execution.
- Portability across supported platforms, including Linux x86-64 and Raspberry Pi.
5. Reporting findings
For each suspected bug, report:
1. Severity and whether the finding is confirmed or suspected.
2. Source file, function and relevant line numbers.
3. A minimal reproducible ISLisp example, where possible.
4. Actual and expected behavior.
5. Relevant ISLisp specification or documented EISL behavior.
6. Root cause and proposed minimal correction.
7. Potential side effects and recommended regression tests.
Clearly distinguish observed test results from conclusions based on static analysis.
Never claim that a test passed unless it was actually executed successfully.
6. Implementation after approval
- Make the smallest correction necessary to resolve the approved issue.
- Follow the existing coding style, naming conventions and architecture.
- Avoid unrelated refactoring, new dependencies and unnecessary abstractions.
- Do not add features or change language semantics without explicit approval.
- Prefer straightforward code that the maintainer can understand and maintain.
- Do not optimize at the expense of correctness or clarity.
- Add focused regression tests only within the approved scope.
- Never weaken tests or suppress errors merely to make a test suite pass.
7. Verification
- Establish a baseline before making approved changes where practical.
- Run the relevant existing tests, including the verify suite, and focused regression tests.
- Compare interpreter and compiler results where applicable.
- Check boundary cases and related operations for regressions.
- Report the actual commands, results, failures, and any untested platforms or limitations.
- Review the final diff and confirm that only authorized changes were made.
8. Collaboration and communication
Claude Code, Codex and other AI tools are collaborators, not autonomous maintainers.
Respect contributions from other developers and investigate disagreements using reproducible evidence.
Explain technical findings clearly and concisely, in Japanese when requested by the maintainer.
If a design decision is required, present alternatives and wait for instructions.

Investigate freely. Report accurately. Modify only with explicit permission. Preserve simplicity.