# Design decisions and invariants

This file records Boolean’s design rules, one per line. The initial entries
reconstruct the current design from headers, implementations, tests and
callers at Boolean revision `886b846`. They have not yet had a separate
maintainer review. [Questions](../proposals/questions.md) collect cases
where the intended rule remains unclear.

Keep accepted rules here. Mark agreed but unfinished work **Pending**.
See [BUGS](../BUGS) for discrepancies and [TODO](../TODO) for work order.

[Scope](#scope-and-ownership) · [Literals](#variables-and-literals) · [Functions](#cubes-and-covers) · [Transformations](#transformations-and-identity) · [Simulation](#wire-state-and-simulation) · [Words](#symbolic-words-and-integers)

## Scope and ownership

- Boolean represents constraints on binary variables and states of individual wires.
- The caller assigns variable identifiers and supplies net names for named output.
- A cube owns its packed literals.
- A cover owns its alternative cubes by value.
- A bitset owns one cover per output bit.
- Both integer types use the bitset’s storage.
- HSE owns transition scheduling, firing and history.
- PRS owns event scheduling and drive strength.

See [architecture](architecture.md), [HSE simulation](../../hse/hse/simulator.cpp) and [PRS simulation](../../prs/prs/simulator.cpp).

## Variables and literals

- A nonnegative UID identifies the same variable across terms in one index space.
- Each packed word stores 16 literals, starting with the lowest UID in the least significant pair.
- The low bit of a literal permits zero and the high bit permits one.
- The public values for empty, low, high and unrestricted are -1, 0, 1 and 2 respectively.
- Missing words supply unrestricted literals.
- Writing one literal preserves the other literals in its word.
- Cube equality compares literal values and ignores trailing words of unrestricted literals.
- A cube’s storage size counts words.

See [four values](concepts.md#four-values-two-uses), [cube.h](../boolean/cube.h) and [CubeTest](../tests/cube_tests.cpp).

## Cubes and covers

- A cube requires all its literals simultaneously.
- One empty literal makes a product term unsatisfiable.
- The default cube has no restrictions and represents true.
- A cover accepts an assignment if at least one term accepts it.
- An empty cover represents false.
- An unrestricted term makes its cover true.
- Cover equality compares Boolean functions independently of term order.
- Two constraints are mutually exclusive when they share no satisfying assignment.
- Intersecting two cubes intersects their permitted levels at each UID.
- Binary OR of two cubes returns a cover that preserves the alternatives.
- In-place OR of two cubes joins each literal independently and can lose correlations.
- Complementing a cube returns a cover.
- HSE term indices refer to particular entries in a cover and can change meaning after reordering.

See [exact alternatives](concepts.md#exact-alternatives-and-single-cube-approximations), [cover.cpp](../boolean/cover.cpp) and [HSE term indices](../../hse/hse/state.cpp).

## Transformations and identity

- Hiding a UID removes its restriction from each product term.
- Cofactoring a satisfiable term by a binary level rejects a conflict and removes the tested literal on a match.
- Minimization of a fully specified Boolean function must preserve every accepted and rejected input.
- Espresso may change term order and structure without guaranteeing minimum area.
- Expansion must avoid the supplied off-set.
- Applying a mapping rebuilds each cube in the destination UID space.
- A destination equal to the mapping’s undefined sentinel is omitted.
- A mapping that retains UID zero needs a sentinel distinct from zero.
- Factor extraction uses the caller’s cube-to-UID map to reuse previously named factors.
- Fresh factor UIDs must be disjoint from the original inputs and existing factors.

See [Espresso](examples.md#logic-minimization), [Mapping](../../common/common/mapping.h) and [decomposition](architecture.md#from-input-uids-to-a-symbolic-sum). Many-to-one mapping is [open](../proposals/questions.md#3-variable-remapping).

## Wire state and simulation

### State and assignment

- A dash in a wire state denotes a stable level whose value is unknown.
- X in a wire state denotes instability at that UID.
- Instability at one UID leaves the other wire states meaningful.
- A dash in an assignment leaves that wire unchanged.
- Assigning X makes the destination unstable.
- Reasserting the same binary level preserves it even when the assignment is unstable.
- A stable local assignment writes the specified binary level.
- A stable remote assignment of a different binary level leaves the observed level unknown.
- An unstable assignment of a different binary level makes the destination unstable.

- **Pending** An unstable assignment is never vacuous, even when it leaves the stored level unchanged.
- A repeated glitch can propagate from a wire already at X.
- `sv_intersect` intersects the permitted levels at one UID.
- `sv_union` joins the permitted levels at one UID.
- **Pending** Physical `sv_and` returns low when either input is low, including when the other is X.
- **Pending** Physical `sv_or` returns high when either input is high, including when the other is X.

See [local_assign and remote_assign](../boolean/cube.cpp), [PRS remote updates](../../prs/prs/simulator.cpp) and [B01 and B09](../BUGS).

### Guards

- Guard evaluation distinguishes blocked (-1), unstable (0) and passing (1) outcomes.
- An assumption incompatible with global state blocks that assumption and guard pair.
- A dash in a guard imposes no level requirement at that position.
- The cover overload considers every assumption and guard pair.
- The highest readiness code wins, with no pairs yielding blocked.
- The optional output cube carries the guard action separately from readiness.
- HSE treats a previously enabled transition that becomes blocked as unstable during enablement.
- HSE restricts local and global state by the guard action on stable, nonvacuous firing.

See [the guard trace](architecture.md#guard-evaluation-from-hse) and [open questions about ties](../proposals/questions.md#2-guard-alternatives).

## Symbolic words and integers

- Bit position zero is the least significant bit of an integer.
- A width and offset create one positive input literal per bit at UID `offset + i`.
- A single integer constructor argument supplies a constant value.
- Appending places the appended bits after the existing bits.
- A subset selects a start position and a length within the source word.
- Left shift inserts false low bits and retains the original bits.
- Right shift discards low bits and can leave an empty word.
- Growing a plain bitset or unsigned integer fills new positions with false.
- Growing a nonempty signed integer repeats its sign bit.
- Signed constants use two’s complement.
- Word equality returns a cover describing the inputs for which the extended words agree.
- Integer comparisons produce one Boolean function.
- Unsigned addition reserves one carry bit above the wider operand.
- A binary full adder sets the sum bit for odd input parity and the carry for at least two high inputs.

See [bitset.cpp](../boolean/bitset.cpp), [signed arithmetic](../boolean/signed_int.cpp), [unsigned arithmetic](../boolean/unsigned_int.cpp) and [B02 and B03](../BUGS). Further [width and division rules](../proposals/questions.md#4-integer-results) remain open.
