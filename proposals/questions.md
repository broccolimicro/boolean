# Questions for the maintainer

## 1. Instability at single-variable gates

### 1.1 Should a stable controlling input mask an unstable input?

**Deferred.** Leave B01 open until the intended use of these gates is clear.

Consider `cube::sv_and` and `cube::sv_or` when X means unstable. A stable
but unknown level (`-`) is a separate case.

| Interpretation | 0 AND X | 1 OR X | Consequence |
| --- | --- | --- | --- |
| A. Evaluate all possible input pairs | X | X | X supplies no pairs, so the result stays empty. |
| B. Model a gate with a controlling input held stable | 0 | 1 | The output can stay stable throughout a glitch. |

The [arithmetic wire rules](../../arithmetic/docs/decisions.md#gates-and-indication)
require B for physical gates. The open question is whether these particular
Boolean helpers represent physical gates or operations on sets of levels.

**Recommendation for now.** Keep current behavior while the question is
deferred. A change would affect both operand orders. A caller that needs
physical masking would give us a concrete way to judge the tradeoff.

**Check.** Use the full gate truth tables described in [B01](../BUGS).
Keep literal set operations and whole-cube operations outside this change.

## 2. Guard alternatives

### 2.1 Can HSE evaluate a guard x OR y with both wires unknown?

**Example.** With local and global states `--` and assumption true,
`passes_guard` returns 1 and action `11` in either term order. With
`x | ~x` it returns 1 and action `--`. These are direct library calls.
Reachability in HSE remains open at the maintainer’s request.

- A. Unknowns can reach this guard. Resolve 2.2 for a production case.
- B. An earlier stage excludes the combination. Identify the invariant and where it is enforced.

**Recommendation.** Trace a transition with both levels initially unknown
through `stripped_encoding()`, dependencies and assumptions before deciding.
This requires an HSE fixture but distinguishes a valid state from a synthetic input.

**Check.** Capture the four arguments at the call in
[simulator::enabled](../../hse/hse/simulator.cpp) and follow the same transition into `fire`.

### 2.2 What information should a tied guard action retain?

**Example.** For the first case in 2.1, intersecting the winning terms
sets both inputs high. Only one high level is required to satisfy the OR.
For stable nonvacuous firing HSE applies the result to both states.

- A. Accumulate all passing evidence. The action is `11`.
- B. Keep only levels required by every winner. The action is `--`, losing the fact that at least one input is high.
- C. Preserve the alternatives as separate states. This keeps the correlation and adds simulator work.

**Recommendation.** If the action records facts guaranteed by the guard,
prefer B for a single cube. If HSE must retain the disjunction, evaluate C.
Preserve the existing implementation until the action’s role is settled.

**Check.** Compare both orders, a shared literal in `xy | xz`, conflicting
literals in `x | ~x` and the state available to the next transition.

## 3. Variable remapping

### 3.1 May two source UIDs map to the same destination in cube::apply?

**Example.** With `Mapping<int> m(-1, false)`, map both 0 and 1 to 2.
Applying it to `cube(0, 1)` leaves UID 2 unrestricted. The dash at UID 1
overwrites the high at UID 0. Reversing the source levels leaves a high.
[HSE graph merging](../../hse/hse/graph.cpp) matches nets by name and region.

- A. Callers guarantee distinct destinations for retained UIDs. This keeps renaming simple but requires checking callers.
- B. Coincident UIDs identify the same variable. Intersect constraints so high and dash give high, and high and low conflict.

**Recommendation.** Check whether a valid source graph can contain aliases
before choosing A. If aliases are legal for predicates, prefer B there.
An assignment or an observed state may need different conflict handling.

**Check.** Swap source order, include two conflicting levels and repeat
across a packed-word boundary. Inspect predicates and actions separately.

## 4. Integer results

### 4.1 Should signed arithmetic widen to preserve the mathematical result?

**Example.** Two three-bit signed operands representing 3 sum to 6.
Four bits encode `0110`. Three bits encode `110`, which means -2.
[B02](../BUGS) also identifies a separate parity error.

- A. Widen enough to preserve the value. Extra output functions can increase circuit size.
- B. Keep the wider operand’s width and wrap. Callers must extend first when overflow matters.

**Recommendation.** Prefer A to match the existing use of extension and
the carry output of unsigned addition. Specify the width independently
of a particular input assignment so symbolic operands have a fixed layout.

**Check.** Test 3 + 3, -4 + -4 and negating -4 at three bits. Inspect both
width and every output bit. Compare symbolic inputs with constants.

### 4.2 What should division produce when the divisor can be zero?

**Example.** A symbolic one-bit divisor can be zero for one assignment
and one for another. A blanket construction error would reject both.

- A. Require the caller to establish a nonzero divisor on the relevant input domain.
- B. Specify a quotient for zero, making division a total circuit function.
- C. Return validity alongside the quotient, changing how callers consume it.

**Recommendation.** Prefer A if callers already guard division. It keeps the
existing interface but leaves zero cases outside the value guarantee.
Check downstream requirements before assigning a fallback bit pattern.

**Check.** Evaluate the same symbolic division at both levels. Keep exact
nonzero division [B03](../BUGS) independent of the zero policy.
