# Building and testing Boolean

Run commands from the Boolean repository root. The [Makefile](../Makefile)
uses C++20 and builds a static library. The examples assume the Bok layout.

| Path relative to Boolean | Used for |
| --- | --- |
| `../common/common/` | Mapping and netlist headers |
| `../common/libcommon.a` | Linking programs and tests |
| `../../googletest/googletest/` | GoogleTest headers and test runner source |
| `../../googletest/build/lib/libgtest.a` | Linking the test binary |

## First build

Follow the [library build](../README.md#build-the-library). With a GoogleTest
source checkout in place, build its library once if missing.

```sh
cmake -S ../../googletest -B ../../googletest/build -DBUILD_GMOCK=OFF
cmake --build ../../googletest/build
```

Build the test binary, run a small integration test and then run everything.

```sh
make tests
./test --gtest_filter=IntegrationTest.CubeCoverInteraction
./test
```

`make tests` links the executable. Running `./test` executes it. Use
`./test --gtest_list_tests` to find names and quote wildcard filters.

## Choosing a check

| Change | GoogleTest filter | Independent expectation |
| --- | --- | --- |
| Packed literals | `'Cube*.*'` | Set UIDs 15 and 16 on either side of a word boundary. Check both and their neighbors. |
| Cover simplification | `'Cover*.*'` | Evaluate all small inputs against the intended truth table before and after the change. |
| Guard evaluation | `CoverComplexTest.GuardFunctions` | Check both readiness and the output cube against the [single-input cases](architecture.md#guard-evaluation-from-hse). |
| Symbolic integers | `'UnsignedIntTest.*:SignedIntTest.*'` | Check each output bit against a small native calculation. Include carry and exact division cases from [BUGS](../BUGS). |

For example, to run the guard test use
`./test --gtest_filter=CoverComplexTest.GuardFunctions`.
For changes to shared behavior, inspect consumers such as HSE and run
affected downstream tests as well. Record which checks actually ran.

## Troubleshooting

- **Missing common headers or linker errors involving common.** Check the
  sibling directory and run `make -C ../common`. Force a relink with
  `make -B tests` after rebuilding common.
- **Missing gtest_main.cc or libgtest.** Use
  `make tests GTEST=/path/to/googletest` with the checkout root that
  contains both `googletest/src` and `build/lib`.
- **A removed header still appears in a dependency file.** Run
  `make clean` and then `make tests`. Cleaning removes generated objects,
  the archive, the test binary and coverage output.

## Coverage

On Debian or Ubuntu, `sudo apt-get install lcov` installs `lcov` and
`genhtml`. Run `make coverage` from the library root. Instrumentation
and disabled optimization can slow the tests considerably.

Use `make clean-coverage` to remove the generated reports and coverage
files listed in the Makefile without rebuilding the library.

The coverage target cleans the build, uses `-O0 --coverage` and writes
`coverage_report/index.html`.
It continues after a failing test. Run `./test` separately to check the exit
status. Save any report you need before cleaning. Return to the default
optimized build with `make clean` followed by `make tests`.
