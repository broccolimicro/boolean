# Boolean functions and simulation state

The library has two paths through the same data. Logic synthesis builds
functions from individual literals up to symbolic integers. Simulation
uses cubes and covers directly to evaluate guards and update wire states.

Read the [concepts guide](concepts.md) for the four literal values and
their meanings. The table follows the representation from a single input
to a word.

| Public type | Storage | What an index selects |
| --- | --- | --- |
| [cube](../boolean/cube.h) | `values` | A packed word containing 16 variable positions |
| [cover](../boolean/cover.h) | `cubes` | One alternative for a single output |
| [bitset](../boolean/bitset.h) | `bits` | One output function |
| [signed_int](../boolean/signed_int.h), [unsigned_int](../boolean/unsigned_int.h) | Inherited `bits` | A binary place, starting at the least significant bit |

An output bit index, a term index and a variable UID have different roles.
For example, bit 0 of a sum can depend on both UID 0 and UID 1. Reordering
terms preserves their disjunction. Reordering bits changes the number.

## Ownership and construction

- [cube](../boolean/cube.cpp) owns `values`. UID `u` selects word `u/16`
  and bit offset `2*(u%16)`. Use nonnegative UIDs. Missing words read as
  dashes. `set` changes one literal. The single-argument constructor
  selects a constant. Passing 6 does not reserve six inputs.
- [cover](../boolean/cover.cpp) owns a vector of alternative cubes. An empty
  cover is false and `cover(1)` contains a universal term. Combining
  `x & y` and `x & ~y` as alternatives admits exactly the assignments
  where x is high. Check this by evaluating all four assignments, independent
  of cube order. The member `espresso()` computes the complement and passes
  the receiver as the set of accepted assignments (the on-set F) to
  the free function. Expansion uses the forbidden assignments (the
  off-set R). The function does not read the don’t-care set D directly.
  It repeats reduction, expansion and redundancy removal while area
  decreases. This heuristic does not guarantee a global minimum.
- [bitset](../boolean/bitset.cpp) owns one cover per output bit.
  `bitset(width, offset)` starts bit i as the positive literal for UID
  `offset+i`. Its `espresso()` mutates each cover. These public vectors
  hold values. Reacquire references after resizing or replacing storage.
- [unsigned_int](../boolean/unsigned_int.cpp) and
  [signed_int](../boolean/signed_int.cpp) inherit that bit storage.
  Constants start with the least significant bit. The unsigned constructor
  consumes bits until the value is zero. Signed arithmetic can use
  `extend()` to supply the sign. Arithmetic builds symbolic bits and
  comparisons return covers. Width and overflow behavior need separate
  checks for each operator.

## From input UIDs to a symbolic sum

Take `unsigned_int a(1, 0), b(1, 1);`. Each constructor builds one cover
with one positive literal. The two inputs refer to distinct UIDs x and y.
In `a + b`, the initial carry is false. The low output cover represents
`(x & ~y) | (~x & y)` and the high output cover represents `x & y`.
For x and y both high the two covers evaluate to low and high respectively,
encoding 2. Both functions remain available for further composition.
A comparison such as `a < b` returns a single condition, here `~x & y`.

The base `bitset` supplies shifts, bitwise logic, slicing and extension.
`subset(start, length)` copies a range and assumes valid bounds. Growing
with `resize` uses virtual `extend()`, false by default and the last bit
for a nonempty signed integer. Multiplication uses shifted partial products.
Division builds quotient bits by comparing and conditionally subtracting
shifted divisors. See [B02 and B03](../BUGS) before relying on arithmetic
results beyond the one-bit addition example.

For factoring, `decompose_hfactor` and `decompose_xfactor` return rewritten
bitsets and populate a caller-owned map from common cubes to UIDs.
New IDs use `offset + factors.size()`. Choose a range disjoint from input
UIDs and retain the map to interpret the new literals. The xfactor path
also considers the complement. These routines are separate from per-bit
Espresso minimization.

## Guard evaluation from HSE

1. In `../hse/hse/simulator.cpp`, `simulator::enabled` passes stripped
   local encoding, global state, assumptions and guard to the cover
   overload of `boolean::passes_guard`. The transition supplies
   `guard_action` as output storage.
2. The cover overload tries each assumption/guard term pair. The cube
   overload checks assumptions against global state, constrains the local
   state and masks unconstrained guard positions. It returns a readiness
   code. The cover keeps the highest code, intersecting the terms of
   equally ranked nonblocked pairs. With no pairs it returns -1.
3. If supplied, `total` receives the accumulated cube with empty literal
   positions changed to dashes by `xoutnulls()`. HSE changes a negative
   result to zero for a previously enabled transition and sets `stable`
   only for a positive result. A Boolean conversion would lose this distinction.

[CoverComplexTest.GuardFunctions](../tests/cover_complex_tests.cpp) checks
a passing case with multiple alternatives and a non-null output. To isolate
one input, use this call with equal local and global states.

```cpp
boolean::cube total;
int ready = boolean::passes_guard(boolean::cube(0, x), boolean::cube(0, x),
    boolean::cover(1), boolean::cover(0, 1), &total);
```

Observed at `886b846` before HSE adjusts readiness, with a fresh total per call

| x | ready | total.get(0) |
| --- | --- | --- |
| 1 | 1 | 1 |
| 0 | -1 | 2 |
| -1 | 0 | 1 |
| 2 | 1 | 1 |

The last row permits high because the stable level is unknown. The third
row produces the same action with different readiness. These observations
cover one literal and a true assumption. For direct probes of tied alternatives,
see [guard questions](../proposals/questions.md#2-guard-alternatives).
Mixed local/global states and runtime verification of firing remain open.

## From guard to state update

In the same simulator, `fire` intersects both global and local state
with `guard_action` when the transition is stable and nonvacuous.
It later applies the remote action to global state with `local_assign`,
applies the annotated action locally and uses `remote_assign` to
reconcile the local encoding with global state. HSE owns the transition
history and timing. Boolean supplies the state transformations.
