# Working on boolean

Follow the project [AGENTS.md](../../AGENTS.md) and use the
[repository recipe](../../REPOSITORY-RECIPE.md) for onboarding or recovery.
Keep edits local to this library unless asked to change a consumer. Leave one
reviewable change uncommitted for the maintainer. Report the diff, checks,
remaining uncertainty and a suggested commit message.

Use the [developer guide](docs/README.md) to find the relevant topic.
Read [decisions](docs/decisions.md) before changing behavior and record
accepted rules there. Keep open questions in [proposals](proposals/README.md).
Check [BUGS](BUGS) for evidence and [TODO](TODO) for the next independent
check.

## Where to look

| Change | Source under boolean/ | Examples under tests/ |
| --- | --- | --- |
| Literal storage or state operations | cube.h and cube.cpp | cube_tests.cpp, cube_complex_tests.cpp |
| Guard evaluation | Both passes_guard overloads in cube.cpp and cover.cpp, then ../hse/hse/simulator.cpp | cover_complex_tests.cpp |
| Minimization | cover.cpp, then bitset.cpp | cover_complex_tests.cpp, bitset_complex_tests.cpp |
| Symbolic arithmetic | bitset, signed_int and unsigned_int header/source pairs | corresponding *_tests.cpp and integration_tests.cpp |

Keep the lowercase types and free functions in namespace `boolean`. Look for
an existing overload before adding a helper. Check the meaning of a literal
at the caller before reusing a set operation for simulation. Test independent
expected values, including output arguments and changes to neighboring UIDs.

## Verification

Follow the [build and test guide](docs/development.md) for dependencies,
filters, rebuilds and coverage. Run `make tests`, the relevant filter and
`./test`. For shared behavior changes inspect callers and run affected
downstream tests within authorized scope. Report inspection separately
from execution.
