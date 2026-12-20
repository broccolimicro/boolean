# From input levels to Boolean functions

Start with the [agreement example](../README.md#try-a-two-input-function).
It has two input variables, x and y, identified by the integers 0 and 1.
A **UID** identifies the same variable wherever it appears. Two independent
inputs need distinct UIDs.

## Reading a term

A **literal** restricts one variable. The positive literal x requires high.
The negative literal ~x requires low. A **cube** combines restrictions with
AND. A **cover** combines cubes with OR. A cover is true if any term matches.

| Expression | Inputs accepted in xy order |
| --- | --- |
| `x` | 10, 11 |
| `x & ~y` | 10 |
| `(x & ~y) \| (~x & y)` | 10, 01 |
| `x & ~x` | None |
| `x \| ~x` | All four |

A **null** function accepts no assignments. A **tautology** accepts every
assignment. An empty cover offers no alternatives, so it is false. A default
cube places no restrictions, so it is true. In C++, `cube(0)` is false
and `cube(0, 0)` restricts input 0 to low.

## Four values, two uses

The same packed literal can describe a constraint on assignments or a wire
in a simulator. The distinction matters when interpreting a result.

| Stored bits | cube::get | Allowed levels in a product term | Wire state |
| --- | --- | --- | --- |
| 01 | 0 | Low only | Stable low |
| 10 | 1 | High only | Stable high |
| 11 | 2 | Either | Stable, level unknown (`-`) |
| 00 | -1 | Neither | Unstable (`X`) |

For example, intersecting `x` and `~x` leaves no satisfying assignment.
An unstable wire in a state can still participate in guard evaluation.
For constraints, use `sv_intersect` and `sv_union`. The current
`sv_and` and `sv_or` propagate X even with a controlling input.
[The physical gate rules](decisions.md#state-and-assignment) require
low AND X to stay low and high OR X to stay high. See [B01](../BUGS).

A repeated unstable drive can generate a new glitch even when the stored
level stays the same. The vacuity check still misses this case (B09).

## Exact alternatives and single-cube approximations

Suppose a pair of inputs must agree. Build `a` for 00 and `b` for 11.
The expression `a | b` returns a cover containing both alternatives.
The assignment `a |= b` updates each literal independently in a single cube.
Both positions become dashes, so 01 and 10 are now allowed too. This is
a bounding cube (supercube). Keep the cover when correlation matters.
Similarly, complementing a cube returns a cover because the complement
of `x & y` needs alternatives `~x | ~y`.

A cover can be simplified in place. `minimize()` removes null terms,
handles a universal term and repeatedly merges compatible pairs.
`espresso()` also explores alternative expansions and reductions.
Cofactoring specializes a function under a restriction. For example,
fixing x high in `(x & y) | (~x & z)` leaves y. Hiding x instead allows
either value of x and leaves `y | z`.

## From one output to a word

A cover describes one output. A `boolean::bitset` groups several outputs.
For instance, `bitset(2, 4)` gives bit 0 input UID 4 and bit 1 input UID 5.
The same constructor pattern applies to symbolic integers. With one argument,
`unsigned_int(4UL)` constructs the constant four. Its bits from low to high
are false, false and true.

Follow the [one-bit adder](architecture.md#from-input-uids-to-a-symbolic-sum)
to see how two input variables produce two output functions.
