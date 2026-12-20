# Open design work

| Topic | Status | Evidence |
| --- | --- | --- |
| [1. Instability at single-variable gates](questions.md#1-instability-at-single-variable-gates) | Deferred by the maintainer | [B01](../BUGS) |
| [2. Guard alternatives](questions.md#2-guard-alternatives) | Reachability and action semantics open | [HSE trace](../docs/architecture.md#guard-evaluation-from-hse) |
| [3. Variable remapping](questions.md#3-variable-remapping) | Caller precondition open | [cube::apply](../boolean/cube.cpp) |
| [4. Integer results](questions.md#4-integer-results) | Width and zero divisor policy open | [B02 and B03](../BUGS) |

Use [questions.md](questions.md) for choices that need a maintainer decision.
Add a separate proposal when comparing implementations requires a design,
validation plan or rollback plan. Keep routine test and repair work in
[TODO](../TODO).

Once a question is settled, record the rule in [decisions](../docs/decisions.md),
update the affected guide and remove the answered question. Retire completed
proposals and remove this index’s links to them.
