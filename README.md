# Boolean [![Tests](https://github.com/broccolimicro/boolean/actions/workflows/test.yml/badge.svg)](https://github.com/broccolimicro/boolean/actions/workflows/test.yml)

Boolean is a C++20 library for building and simplifying Boolean functions,
describing arithmetic circuits and evaluating guards in wire-level simulations.
You can construct a function before you know the values of its inputs.

## Build the library

Run these commands from the Boolean repository in a Bok checkout. You need
a C++20 compiler, Make and the sibling `../common` library.

```sh
make -C ../common
make
```

This builds `../common/libcommon.a` and `libboolean.a`. For GoogleTest setup,
focused tests and coverage, see the [build and test guide](docs/development.md).

## Try a two-input function

Suppose a circuit should turn on when its two inputs agree. It accepts
`00` and `11`. Each accepted combination is a **cube**. Their union is a
**cover**. Save this example as `/tmp/agree.cpp`.

```cpp
#include <boolean/cover.h>
#include <iostream>

int main() {
	using boolean::cube;
	cube bothLow = cube(0, 0) & cube(1, 0);
	cube bothHigh = cube(0, 1) & cube(1, 1);
	boolean::cover agree = bothLow | bothHigh;

	for (int x = 0; x <= 1; x++) {
		for (int y = 0; y <= 1; y++) {
			cube input = cube(0, x) & cube(1, y);
			bool accepted = !boolean::are_mutex(input, agree);
			std::cout << x << y << " -> " << accepted << '\n';
		}
	}
}
```

The first argument of `cube(0, x)` identifies the input and the second
sets its level. `are_mutex` asks whether the input and the function have
no assignment in common. Negating it gives the output for a complete input.

```sh
c++ -std=c++20 -I. -I../common /tmp/agree.cpp libboolean.a ../common/libcommon.a -o /tmp/agree
/tmp/agree
```

Expected output

```text
00 -> 1
01 -> 0
10 -> 0
11 -> 1
```

## Explore the library

- [Six runnable C++ examples](docs/examples.md) cover cubes, covers, Espresso, bitsets and signed and unsigned arithmetic.
- [Concepts](docs/concepts.md) explains why replacing `bothLow | bothHigh`
  with `bothLow |= bothHigh` would admit all four inputs.
- [Architecture](docs/architecture.md) traces a symbolic adder and a
  simulator guard through the implementation.
- [Developer documentation](docs/README.md) connects the guides, design
  decisions, open questions and test instructions.

Check [known issues](BUGS) before relying on symbolic arithmetic. The current
implementation gives incorrect results for some additions and divisions.

## License

Licensed by Cornell University under GNU GPL v3.

Written by Ned Bingham.
Copyright © 2020 Cornell University.

Haystack is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Haystack is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

A copy of the GNU General Public License may be found in COPYRIGHT.
Otherwise, see <https://www.gnu.org/licenses/>.

