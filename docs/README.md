# Boolean developer guide

New to the library? [Build and run the agreement example](../README.md).
Then follow the path that matches your task.

| I want to… | Start here | Try next |
| --- | --- | --- |
| Run a C++ example | [Six standalone programs](examples.md) | [Minimize a function](examples.md#logic-minimization) |
| Understand a literal, a cube or a cover | [Concepts](concepts.md) | [Exact alternatives and supercubes](concepts.md#exact-alternatives-and-single-cube-approximations) |
| Change a representation | [Ownership and construction](architecture.md#ownership-and-construction) | [Check boundaries](development.md#choosing-a-check) |
| Follow symbolic arithmetic | [One-bit adder](architecture.md#from-input-uids-to-a-symbolic-sum) | [Known failures B02 and B03](../BUGS) |
| Trace a simulator transition | [Guard evaluation](architecture.md#guard-evaluation-from-hse) | [State update](architecture.md#from-guard-to-state-update) |
| Build or troubleshoot tests | [Development](development.md) | [Source and test map](../AGENTS.md#where-to-look) |

## Before changing behavior

Read [decisions](decisions.md) for the reconstructed invariants and their review status. The guides describe
the current implementation. [Proposals](../proposals/README.md) collect
open choices. Check [BUGS](../BUGS) for reproductions and [TODO](../TODO)
for the next independent change and its acceptance checks.
