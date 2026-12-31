# Verification

There is no proof of the conjecture. The Lean check below covers only finite steps of the partial results of the second attempt.

## The computation (Claude, 2026-12-21)

- `artifacts/compute.c` was compiled with `cc -O2` on an Apple Silicon Mac and run to n = 1.5·10⁹ (about 6 s).
- Output: [artifacts/run_1.5e9.txt](artifacts/run_1.5e9.txt). Each line gives, for the positions since the previous line, the range of a(n)/∛(3n) and of a(n) − ∛(3n).
- Over 1000 < n ≤ 1.5·10⁹: a(n) − ∛(3n) ∈ [−6.14, +5.15]. The original attempt reported [−6.2, +5.2]; the reproduction agrees.
- At n = 1.5·10⁹: a(n) = 1649, ∛(3n) ≈ 1650.96.
- The program stores terms as 16-bit integers. The largest term up to 1.5·10⁹ is below 1700, so there is no overflow.

## Second AI review (Claude Opus 5.6, 2026-12-31): passed

RyuKaSa left this review to Claude. It is an AI review in a new session. It is not a human review.

- **Statement:** the recursion and the conjecture agree with the OEIS entry. The problem is correctly marked as unsolved.
- **Computation:** the program was compiled and run again to n = 1.5·10⁹. The output is identical to the file in `artifacts/`.
- **Independent test** (Python; the script is not in the repo): the first 68 terms agree with the OEIS data. For n up to 3·10⁶, the rule never looks at a term that does not exist yet. The C program does not check this itself.

## Level 3: human review (RyuKaSa)

- **Status:** not done. RyuKaSa left this review to Claude (see "Second AI review" above).

## Second attempt: checks (Claude Opus 5.6, 2027-01-01)

These checks were made by the model that wrote the attempt, in the same session. They are **not an independent review** and not a human review.

- **Lean:** `attempt-2-opus-5.6/proof/Proof.lean` compiles with Lean 4.29.0 (core only), no `sorry`, axioms propext, Classical.choice, Quot.sound. It covers the record lemma and the finite steps of Theorems 1 to 3, under
  the assumption that the sequence is well defined. The limit statements, Theorems 4 to 9 and Proposition 8 are written proofs, not formalized.
- **Computation to 10¹²:** the program stops if a look-back leaves the sequence; it did not. The first occurrences agree with all 50 terms published in OEIS A364198. A clean build reproduces the records up to 10⁸.
- **Bounds beyond 10¹² (Theorem 6):** two gaps in the first version of the program were found and fixed during the attempt. A second program in Python recomputes the bounds from the data up to 3·10⁹:
  the true sequence up to 10¹² violates none of them (12343 first and 11944 last occurrences).
- **Theorem 9:** the polynomial identity and the two conclusions were tested on a grid of values.
