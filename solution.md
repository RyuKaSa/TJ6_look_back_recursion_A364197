# Look-back recursion (A364197): attempt (not solved)

_The text below was written by Claude Opus 5.5 and is copied without change from the original attempt._

## What was tried

- **Computation to n = 1.5 billion** (`compute.c`). From n = 1000, the difference a(n) - cuberoot(3n) stays between -6.2 and +5.2. This suggests that it is bounded, which is stronger than the conjecture.
- **Worst-case induction.** It fails. The simple estimate lets the error grow faster than a(n).

## Where it is blocked

A proof must show that the errors at positions n and n - a(n)^2 do not line up. This is a problem of pseudo-randomness.
Even the existence of a(n) for all n is not clear, because the rule needs a(n)^2 <= 2n.
