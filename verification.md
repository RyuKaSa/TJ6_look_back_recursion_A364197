# Verification

There is no proof, so there is no Lean check.

## The computation (Claude, 2026-12-21)

- `artifacts/compute.c` was compiled with `cc -O2` on an Apple Silicon Mac and run to n = 1.5·10⁹ (about 6 s).
- Output: [artifacts/run_1.5e9.txt](artifacts/run_1.5e9.txt). Each line gives, for the positions since the previous line, the range of a(n)/∛(3n) and of a(n) − ∛(3n).
- Over 1000 < n ≤ 1.5·10⁹: a(n) − ∛(3n) ∈ [−6.14, +5.15]. The original attempt reported [−6.2, +5.2]; the reproduction agrees.
- At n = 1.5·10⁹: a(n) = 1649, ∛(3n) ≈ 1650.96.
- The program stores terms as 16-bit integers. The largest term up to 1.5·10⁹ is below 1700, so there is no overflow.

## Level 3: human review (RyuKaSa)

- **Status:** not yet.
