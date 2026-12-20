# Boolean by example

Use these six standalone programs to build a circuit from literals,
transform its logic and inspect symbolic outputs. For small circuits,
enumerating inputs as in the [agreement example](../README.md#try-a-two-input-function)
also gives a simple way to verify that a transformation preserves the
function. The same operations can form part of a formal verification tool.

[Cube](#cube) · [Cover](#cover) · [Logic minimization](#logic-minimization) ·
[Bitset](#bitset) · [Unsigned integer](#unsigned-integer) · [Signed integer](#signed-integer)

[Build the libraries](../README.md#build-the-library) once. Save any one
program as `/tmp/example.cpp` and run these commands from the Boolean root.

```sh
c++ -std=c++20 -I. -I../common /tmp/example.cpp libboolean.a ../common/libcommon.a -o /tmp/example
/tmp/example
```

## Cube

Assign x, y and z the variable identifiers 0, 1 and 2. The term
`x & ~y & z` requires the levels 1, 0 and 1. Start with just the first
two literals and leave z unrestricted.

```cpp
#include <boolean/cube.h>
#include <iostream>

int main() {
	using namespace boolean;

	cube a(0, 1);  // Variable 0 is true (positive)
	cube b(1, 0);  // Variable 1 is false (negative)
	cube c = a & b;  // Logical AND of cubes

	std::cout << c << std::endl;
}
```

The output `[10--------------]` starts with the two constrained levels.
The remaining positions in the packed word are unrestricted. See the
[four-value table](concepts.md#four-values-two-uses) for the encodings.

## Cover

A sum of products is an OR of AND terms. Here both terms require y low,
and at least one of x and z must be high. A cover can represent any
Boolean function by listing its satisfying assignments as cubes.

```cpp
#include <boolean/cover.h>
#include <iostream>

int main() {
	using namespace boolean;

	cube a(0, 1);  // x
	cube b(1, 0);  // ~y
	cube c(2, 1);  // z

	cover f1 = a & b;  // x & ~y
	cover f2 = b & c;  // ~y & z
	cover result = f1 | f2;  // x & ~y | ~y & z

	std::cout << result << std::endl;
}
```

Read `[10--------------] [-01-------------]` as two alternatives.
Input 001 matches the second term. Input 111 matches neither.

## Logic minimization

The three terms below accept 11, 10 and 01. Only 00 must stay off.
The on-set F holds the terms to simplify. There are no don’t-care
assignments in D, so the off-set R is the complement of F.

```cpp
#include <boolean/cover.h>
#include <iostream>

int main() {
	using namespace boolean;

	cover F;
	F.push_back(cube(0, 1) & cube(1, 1));  // x & y
	F.push_back(cube(0, 1) & cube(1, 0));  // x & ~y
	F.push_back(cube(0, 0) & cube(1, 1));  // ~x & y

	cover D;  // Don't care set (empty)
	cover R = ~F;  // Off-set (complement of F)
	espresso(F, D, R);

	std::cout << "Minimized function: " << F << std::endl;
}
```

The simplified function is `x | y`. Either term can print first.
Espresso expands terms while avoiding R, removes redundant terms and
tries reducing and expanding again to find a smaller cover. It is a
heuristic. Verify the accepted inputs independently of term order or
minimum size. See [the implementation notes](architecture.md#ownership-and-construction)
for how the free function uses its arguments.

## Bitset

Each bit is a cover. Use `&`, `|`, `^` and `~` for bitwise AND, OR, XOR and
NOT. Shifting left by one inserts a low bit, so AND with the original
word detects neighboring high inputs.

```cpp
#include <boolean/bitset.h>
#include <iostream>

int main() {
	using namespace boolean;

	bitset b(4, 0);

	bitset result = b & (b << 1);  // AND with shifted version
	result.espresso();  // Minimize each bit function

	bitset subset = result.subset(0, 2);  // Get bits 0 and 1

	std::cout << subset.bits[0] << " / " << subset.bits[1] << std::endl;
}
```

The program prints `gnd / [11--------------]`. The low output is always false. Bit 1 requires both input bits 0 and 1
high. The second argument to `subset` is a length. Use `cofactor` to
specialize outputs for a fixed input, or explore partitioning and
[decomposition](architecture.md#from-input-uids-to-a-symbolic-sum)
to factor common logic across outputs.

## Unsigned integer

A width and offset create symbolic inputs. One argument constructs a
constant. The number 8 needs four bits in binary (1000). Addition builds
sum and carry functions, multiplication combines shifted partial products
and comparison produces one cover.

```cpp
#include <boolean/unsigned_int.h>
#include <iostream>

int main() {
	using namespace boolean;

	unsigned_int a(4, 0);  // 4-bit value using variables 0-3
	unsigned_int b(8);     // Constant 8 in four bits

	unsigned_int sum = a + b;
	unsigned_int product = a * b;

	cover comparison = (a < b);  // Returns a cover representing when a < b

	std::cout << sum.bits.size() << " sum bits, " << product.bits.size() << " product bits" << std::endl;
	std::cout << comparison << std::endl;
}
```

The example prints five sum bits, eight product bits and the comparison
`[---0------------]`. The comparison describes inputs below eight. For this four-bit input,
that means bit 3 is low. Inspect the output width before connecting a
sum to a fixed-width circuit, since the final carry occupies another bit.

## Signed integer

A four-bit two’s complement input uses bit 3 as its sign. The signed
type extends a nonempty word by repeating its sign bit. This example
constructs a difference, a negation and a comparison with zero.

```cpp
#include <boolean/signed_int.h>
#include <iostream>

int main() {
	using namespace boolean;

	signed_int a(4, 0);   // 4-bit signed value using variables 0-3
	signed_int b(-5);     // Constant with value -5

	signed_int difference = a - b;
	signed_int negated = -a;     // Two's complement negation

	cover is_negative = (a < signed_int(0));  // Check if a is negative

	std::cout << difference.bits.size() << " difference bits, " << negated.bits.size() << " negation bits" << std::endl;
	std::cout << is_negative << std::endl;
}
```

The example prints four bits for each arithmetic result and
`[---1------------]` for the comparison, selecting inputs with bit 3 high. Both integer
types expose addition, subtraction, multiplication and division. The
examples demonstrate construction and print selected outputs. See
[B02 and B03](../BUGS) for known arithmetic failures before relying
on a generated circuit.
