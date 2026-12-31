# Second attempt (Claude Opus 5.6, 2026-12-31 to 2027-01-01)

**The conjecture a(n) ~ (3n)^(1/3) is still not proved.** This folder has partial results, one of them conditional on an unproved property, and data.
The predictions were recorded before the attempt.

| | |
|---|---|
| [notes.md](notes.md) | theorems with proofs, prior work, and why the attempt stops |
| [proof/Proof.lean](proof/Proof.lean) | Lean 4 core: the record lemma and the finite steps of Theorems 1 to 3 (assuming that the sequence is well defined) |
| [data/records_1e12.txt](data/records_1e12.txt) | for each value k: first index, the term before it, last index ≤ 10¹² |
| [code/](code) | programs |

## Results

1. **Computed to n = 10¹²** (the first attempt: 1.5·10⁹). For 1000 < n ≤ 10¹², a(n) − ∛(3n) lies between −6.143 (n = 96450) and 5.154 (n = 9784). No look-back leaves the sequence.
2. **Bounds far beyond the computed range** (Theorem 6, computer-assisted, integer arithmetic). The sequence is well defined at least up to n = 1.7·10²⁸, and

   | n up to | a(n)/∛(3n) lies between (from n = 10¹² on) |
   |---|---|
   | 10¹⁴ | 0.9984 and 1.0016 |
   | 10¹⁶ | 0.9930 and 1.0071 |
   | 10¹⁸ | 0.9681 and 1.0332 |
   | 10²⁰ | 0.8621 and 1.1652 |
   | 10²¹ | 0.7317 and 1.3953 |

   Test of the method: the bounds computed from the data up to 3·10⁹ only were compared with the true sequence up to 10¹² (12343 first and 11944 last occurrences): no violation.
3. **If the sequence is well defined** for all n: liminf and limsup of a(n)/∛(3n) satisfy 1/L² ≤ ℓ ≤ 1 ≤ L ≤ 1/ℓ², so either one-sided bound proves the conjecture (Theorems 2 and 3).
   The version of Theorem 3 that uses rare record jumps was **published earlier by Qwert-ly** (Open Math Agents); see "Prior work" in the notes.
4. **Half-fair neighbours are enough** (Theorem 9): the conjecture follows if the terms next to the extreme chains are, on average, more than half of the way from the worst possible level to the typical one.
   A related quantity is measured at 0.58 to 0.68. The condition itself is not proved.

## Search for a counter-mechanism

`code/adversary.c` chooses the starting data by hill climbing, to make the errors grow. A counterexample must keep the range of the errors growing by a factor 2 each time k doubles.
The search reached factors of 1.24 to 1.71 while it could choose the data, and 0.84 to 1.11 afterwards. This was a small search (k from 30 to 800, six runs), and it proves nothing.

## Reproduce

```
cc -O3 -o records code/records.c -lm && ./records 1e12 28 records.txt     # about 70 minutes, 0.5 GB
cc -O2 -o propagate code/propagate.c -lm && ./propagate data/records_1e12.txt 2 120000000
python3 code/exact_range.py data/records_1e12.txt
cd proof && lean Proof.lean
```

`code/check_corridor.py SHORT LONG` compares the bounds from a short run with the records of a longer one.
