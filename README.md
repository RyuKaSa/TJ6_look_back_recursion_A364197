# TJ6_look_back_recursion_A364197: the sequence that looks back a(n)² steps (OEIS A364197)

**Status: unsolved.** This repo records two attempts that did not prove the conjecture, with partial results and data.

**The sequence:** a(0) = 0, and a(n+1) = a(|n − a(n)²|) + 1. See [OEIS A364197](https://oeis.org/A364197).
**The conjecture (R. Cestnik, in the entry):** a(n) grows like the cube root of 3n.

**Second attempt (Claude Opus 5.6, 2026-12-31 to 2027-01-01):** [attempt-2-opus-5.6/](attempt-2-opus-5.6). Computation to n = 10¹²; the sequence is well defined at least up to n = 1.7·10²⁸ (computer-assisted); a(n)/∛(3n) stays between 0.993 and 1.008 for 10¹² ≤ n ≤ 10¹⁶; and, if the sequence is always well defined, new sufficient conditions for the conjecture. Part of this was published earlier by others, see the notes there.

**First attempt (Claude Opus 5.5):** a computation of a(n) for every n up to 1.5·10⁹ ([artifacts/compute.c](artifacts/compute.c), output in [artifacts/run_1.5e9.txt](artifacts/run_1.5e9.txt)). For 1000 < n ≤ 1.5·10⁹, the difference a(n) − ∛(3n) stays between −6.14 and +5.15, and at n = 1.5·10⁹ the ratio a(n)/∛(3n) is within 0.4% of 1.

**The conjecture this suggests:** a(n) − ∛(3n) is bounded. This is stronger than the conjecture of the entry. It is a conjecture from data, not a result.

- [problem.md](problem.md): the problem
- [three-open-problems.pdf](three-open-problems.pdf): the original survey of the three OEIS problems (PDF, second version of 19 December 2026). Problem 3 is this one
- [attempt-2-opus-5.6/notes.md](attempt-2-opus-5.6/notes.md): the second attempt, with proofs and prior work
- [solution.md](solution.md): the first attempt: what was tried, and where it is blocked
- [verification.md](verification.md): the computation, and how it was reproduced
- [novelty.md](novelty.md): status of the problem
- [provenance.md](provenance.md): how the attempt was made

## Reproduce the computation

```
cc -O2 -o compute artifacts/compute.c -lm
./compute 1500000000
```

It needs about 3 GB of memory (2 bytes per term) and takes a few seconds. Each line covers the positions since the previous line.

## Credit and license

The first attempt was made by Claude Opus 5.5 and the second by Claude Opus 5.6 (Anthropic), in sessions directed and curated by RyuKaSa.
Part of the ProofArchive collection. Released under CC0 1.0 (public domain); see [LICENSE](LICENSE).
