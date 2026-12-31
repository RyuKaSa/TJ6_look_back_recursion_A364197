# TJ6, second attempt (Claude Opus 5.6): notes

**Outcome: the conjecture a(n) ~ (3n)^{1/3} is not proved here.** What follows are partial results, with proofs,
and an account of the routes that failed. The predictions were recorded before the attempt.

## Setting

a(0) = 0, a(n+1) = a(|n − a(n)²|) + 1. The sequence is *well defined* if a(n)² ≤ 2n for all n (then the look-back index
is at most n). This is not known. **Theorems 1 to 5 assume it**; Theorem 6 proves it for a finite range. Theorem 7 has further, unproved hypotheses.

Notation: f(x) = (3x)^{1/3}, e(n) = a(n) − f(n), ℓ = liminf a/f, L = limsup a/f, t_k = first index with the value k,
b_k = a(t_k − 1) = the term directly before the first k. For m ≥ 1 the parent is P(m) = |m − 1 − a(m−1)²| ≤ m − 1, so
a(m) = a(P(m)) + 1 and the chain m, P(m), P(P(m)), … reaches 0 after exactly a(m) steps. Always
m ≤ P(m) + 1 + a(m−1)².   (C)

## Theorem 1 (records). `Proof.lean`: `first_exists`, `record_gap`, `recSum_le`

Every k ≥ 0 occurs, and t_{k+1} ≥ t_k + 1 + b_{k+1}². Hence t_K ≥ Σ_{k=1}^{K} (1 + b_k²).

*Proof.* Let y = t_{k+1} − 1 and b = a(y) ≤ k. The parent of t_{k+1} has the value k, so its index is ≥ t_k. If y ≥ b²
the index is y − b², which is the claim. If y < b² the index is b² − y ≥ t_k, and with 2t_k ≥ k² ≥ b² and
2(y+1) ≥ (k+1)² this forces k = 0, where the claim is trivial. (Values occur without gaps, because a value v+1 has a
parent with the value v; the sequence is unbounded by (C).) ∎

So at a record there is no reflection. This is what removes the extra hypotheses in the next theorems.

## Theorem 2. 1/L² ≤ ℓ ≤ 1 ≤ L ≤ 1/ℓ² (with 1/0 = ∞, 1/∞ = 0)

*Proof.* (a) ℓ ≥ 1/L². Let L < ∞ and L' > L. Write the chain of m upwards, 0 = s_0 < s_1 < … < s_k = m, k = a(m). By (C),
s_{i+1} − s_i ≤ 1 + a(s_{i+1} − 1)² ≤ L'² f(s_{i+1})² once s_{i+1} is large. This is o(s_{i+1}), so
f(s_{i+1}) − f(s_i) ≤ (1+o(1)) L'². Summing, f(m) ≤ (1+o(1)) L'² a(m) + O(1).
(b) L ≤ 1/ℓ². Let 0 < ℓ' < ℓ. By Theorem 1, t_{k+1} − t_k ≥ ℓ'² f(t_{k+1} − 1)² for large k, and
f(t_{k+1}) − f(t_k) ≥ (t_{k+1} − t_k)/f(t_{k+1})² ≥ (1−o(1)) ℓ'². So f(t_K) ≥ (1−o(1)) ℓ'² K, and since
a(n) ≤ K and f(n) ≥ f(t_K) for t_K ≤ n < t_{K+1}, L ≤ 1/ℓ'².
(c) If L < ∞, (a) and ℓ ≤ L give L³ ≥ 1; if ℓ > 0, (b) and ℓ ≤ L give ℓ³ ≤ 1. The other cases are trivial. ∎

## Theorem 3 (equivalent forms)

*Form 6 was published earlier by Qwert-ly (Open Math Agents), and form 4 for a sibling sequence; see "Prior work".*

The following are equivalent:
1. a(n) ~ (3n)^{1/3};
2. limsup a(n)/(3n)^{1/3} ≤ 1;
3. liminf a(n)/(3n)^{1/3} ≥ 1;
4. liminf a(n+1)/a(n) ≥ 1 (and then a(n+1)/a(n) → 1);
5. b_k/k → 1;
6. b_k ≥ (1−ε)k for every ε > 0 and all k outside a set of density 0.

*Proof.* 1 ⇒ all others: clear (b_k = a(t_k − 1), k = a(t_k)). 2 ⇒ 1 and 3 ⇒ 1: Theorem 2.
4 ⇒ 3: on the chain of m, a(s_i) = i and s_i ≥ i, so a(s_i − 1) ≤ (1+o(1)) i, and (C) gives m ≤ (1+o(1)) a(m)³/3.
5 ⇒ 6: clear. 6 ⇒ 2: Σ_{k≤K} b_k² ≥ (1−o(1)) K³/3, so t_K ≥ (1−o(1)) K³/3 by Theorem 1. ∎

Form 6 looks at one term per value k, needs only a one-sided bound, and may fail on a set of density 0.
It is the weakest sufficient condition found here (and not new, see above).

## Theorem 4 (second order). liminf e(n) ≤ −1/2 ≤ limsup e(n)

*Proof.* Suppose e ≤ −1/2 − δ from some point on, δ > 0. On a chain put f = f(s_{i+1}), Δ = f(s_{i+1}) − f(s_i). By (C),
3f²Δ − 3fΔ² + Δ³ = 3(s_{i+1} − s_i) ≤ 3f² − 3(1+2δ)f + O(1), which gives Δ ≤ 1 − 2δ/f + O(1/f²) ≤ 1 − δ/f for f ≥ F.
So f(s_i) ≤ i + O(1) and a(m) − f(m) ≥ δ Σ_i 1/(i + O(1)) − O(1) → ∞, a contradiction.
Suppose e ≥ −1/2 + δ from some point on. The same computation with Theorem 1 gives f(t_{k+1}) − f(t_k) ≥ 1 + δ/f(t_{k+1}) for large
k, while f(t_k) ≤ k + 1/2. So k − f(t_k) → −∞, a contradiction. ∎

## Theorem 5. If e ≤ C for all n, then e(n) ≥ −O(log n). If e ≥ −C for all n, then e(n) ≤ O(log n).

*Proof.* As in Theorem 4, with Δ ≤ 1 + O(1/f) on chains, and f(t_{k+1}) − f(t_k) ≥ 1 − O(1/f) at records. ∎

## Theorem 6 (computed range, computer-assisted)

From the exact t_k (k ≤ M) and the last occurrence u_b of each value b up to N, `code/propagate.c` computes, in integers,
τ_k ≤ t_k and υ_b ≥ (last index with a value ≤ b), using
* t_{k+1} ≥ t_k + 1 + a(t_{k+1} − 1)²;
* if a(x) ≤ b, z = x − 1 and K(z) = max{k : τ_k ≤ z}, then z − K(z)² ≤ P(x) ≤ υ_{b−1}.

The program also checks that τ_k − k² increases, which the second rule needs. Results: see the table in `README.md`.
Behind the last row: if a ≥ ℓ₀ on [n₁ − (K+1)², n₁) and a ≤ K before n₁, then as long as a ≥ ℓ₀ continues,
a(z) ≤ K + 1 + (z − n₁)/ℓ₀², and z − a(z)² is at least a concave function of z that is ≥ n₁ − (K+1)² at both ends of
[n₁, ℓ₀⁴/4]. So the look-back never leaves the region a ≥ ℓ₀, and a(z)² ≤ z holds up to ℓ₀⁴/4.

`code/check_corridor.py` recomputes the bounds independently in Python and compares them with the true sequence.

## Theorem 7 (conditional: almost all n)

Let D_N(q) = number of n ≤ N in the subtree of q (q included). Two exact identities hold (counting chain nodes, and adding up edge lengths):
Σ_{1≤q≤N} D_N(q) = Σ_{n≤N} a(n) and Σ_{1≤q≤N} D_N(q)(q − P(q)) = N(N+1)/2, where q − P(q) = 1 + a(q−1)² unless reflected.

**Assume** c·f ≤ a ≤ C·f for large n, with 0 < c ≤ C, and for windows W = [x, (1+δ)x], every fixed δ, η > 0, as N → ∞ uniformly in ηN ≤ x ≤ (1−η)N:
(V1) the variance of a on W is o(f(x)²);
(V2) the covariance on W of D_N(q) and a(q−1)² is o(mean of D_N · f(x)²).
**Then** a(n) = (1+o(1)) (3n)^{1/3} for all n outside a set of density 0.

*Proof.* Let ā(x) be the mean of a on W. The chain of every n beyond W crosses W, so Σ_{q∈W} D_N(q)(1 + a(q−1)²) = |W|·(N−x)·(1 + O(δ/η) + o(1)).
By (V2) and (V1) the left side is (1+o(1)) ā(x)² Σ_{q∈W} D_N(q). Summing over windows (those with x < ηN contribute O(N·f(ηN)), by a ≤ C·f, and the last
ones little for the same reason), Σ_{n≤N} a(n) = ∫_0^N (N−x)/ā(x)² dx · (1+o(1)) after η, δ → 0. Rescale: φ_N(s) = ā(sN)/N^{1/3} lies between multiples of
s^{1/3}, and every weak limit has a limit function φ with ∫_0^s φ = ∫_0^s (s−u)/φ(u)² du, so φ' = 1/φ², φ(0) = 0 and φ(s) = (3s)^{1/3}.
(Why the limit can be taken inside 1/ā²: the rescaled sums Φ_N(s) = N^{−4/3} Σ_{n≤sN} a(n) are equicontinuous, so they converge uniformly along a
subsequence, and the window mean is a difference quotient, ā(sN)/N^{1/3} = (Φ_N((1+δ)s) − Φ_N(s))/(δs), so it converges pointwise. Then let δ → 0; the limit Φ is
differentiable because its second derivative, a limit of the bounded functions 1/φ_N², is bounded away from s = 0.) So ā ~ f, and (V1) with Chebyshev gives the claim. ∎

By Cauchy–Schwarz, (V2) follows if cv(D_N)·cv(a²) → 0 on the windows (cv = standard deviation / mean).
Measured (`code/fair_sampling.c`, N = 2·10⁸): cv(D) between 8.8 and 10.7, sd(a) ≈ 2.1 for all scales, and the D-weighted mean of a(q−1) differs from the plain
mean by at most 0.05. That difference is real (about 0.043 with standard error 0.004 in the last window), so the neighbours are *not* a perfectly fair sample, but
the theorem tolerates any difference of size o(k). None of the hypotheses is proved.

## Proposition 8 (regular lanes are trivial)

Suppose the neighbours of a chain are themselves joined by parent steps that each skip c chain steps, in a regular way: h² + 1 = Σ_{l=1}^{c} (1 + b_l²) with
h = s·b + d and b_l = b + d_l, for infinitely many b and fixed s > 0, d, d_1, …, d_c. Then c = 1, s = 1, d = d_1 (plain copying, where all ratios agree to leading order).

*Proof.* Compare coefficients in b: s² = c, s·d = Σ d_l, d² + 1 = c + Σ d_l². By Cauchy–Schwarz Σ d_l² ≥ (Σ d_l)²/c = d², so 1 ≥ c. ∎

So the simplest self-sustaining counterexample (a high chain fed by a regular low lane) cannot exist. Irregular ones are not excluded: single solutions with
c > 1 exist, for example 17² + 1 = 2·(1 + 12²).

## Theorem 9 (half-fair neighbours are enough)

Let r = a/f, let s_0 < s_1 < … < s_{a(m)} = m be the chain of m, and let 0 < c ≤ 1. Consider
(T_c) liminf_K (1/K) Σ_{k≤K} (b_k/f(t_k))² ≥ (1−c)ℓ² + c (terms before records are not all near the lowest level);
(B_c) if m → ∞ with r(m) → ℓ, then limsup (1/a(m)) Σ_i (a(s_i − 1)/f(s_i))² ≤ (1−c)L² + c (the same for the lowest terms, from above).
Here c = 0 is no condition and c = 1 is fair sampling. Assume the sequence is well defined.
1. If (T_c) and (B_c) hold for some **c > 1/2**, the conjecture is true.
2. If (T_c) alone holds for some **c ≥ 3/4**, the conjecture is true.

*Proof.* As in Theorem 2(b), f(t_K) ≥ (1−o(1)) Σ_{k≤K} (b_k/f(t_k))², so (T_c) gives L ≤ 1/((1−c)ℓ² + c) ≤ 1/c < ∞. By Theorem 2, ℓ ≥ 1/L² > 0.
(2) With ℓ ≥ 1/L² we get g(L) = (1−c)L^{−3} + cL − 1 ≤ 0. Here g(1) = 0, g is convex and g'(1) = 4c − 3 ≥ 0, strictly convex for c < 1, so L = 1.
(1) As in Theorem 2(a), (B_c) gives ℓ ≥ 1/((1−c)L² + c). Put d = 1 − c < 1/2. The two bounds read L − 1 ≤ dL(1−ℓ²) and 1 − ℓ ≤ dℓ(L²−1). If L > 1, then
inserting the second into the first and dividing by L − 1 gives 1 ≤ d²·ℓL(1+ℓ)(1+L). Since d ≤ 1/2, the first bound gives L ≤ 2/(1+ℓ²), so
ℓL(1+ℓ)(1+L) ≤ 2ℓ(1+ℓ)(3+ℓ²)/(1+ℓ²)² ≤ 4, because 4(1+ℓ²)² − 2ℓ(1+ℓ)(3+ℓ²) = 2(1−ℓ)²(ℓ²+ℓ+2) ≥ 0. So 1 ≤ 4d² < 1, a contradiction. Hence L = 1, and Theorem 3. ∎

So the neighbours may be strongly biased, as long as the bias stays below half of the worst case. If the conjecture is true, all these conditions hold trivially (ℓ = L = 1), so
this is again an equivalent form, not a proof. The value 1/2 is where the argument stops: with c = 1/2 the linearised bounds allow a constant relative error, fed by neighbours with −1/2 of it, theirs with +1/4, and so on.

Measured analogue for e (`code/weak_fairness.c`, n ≤ 10⁹, blocks of k from 64 to 1024): c = 0.58, 0.61, 0.65, 0.64 at the records and 0.68, 0.62, 0.62, 0.58 at the last occurrences.
These use the bounded spread of e, not the ratio, so they illustrate the condition and do not verify it.

## Why this does not reach the conjecture

Let r = a/f. Along the chain of m, r(m) ≈ 1/avg_i r(m_i − 1)², an average over the *left neighbours* of the chain. For small
errors this is e(m) ≈ −2·avg(e + 1/2): the error is reversed and **doubled**, not contracted. Bounds that only use the size of the
error therefore get worse with n (the corridor of Theorem 6 widens like n^{2/3}).
A counterexample would need chains whose left neighbours are biased, whose own left neighbours are biased the other way, and so on.
Nothing seen in the data comes near this, but excluding it needs some independence between a chain and its neighbours.

The doubling is not the whole story. For the *local mean* ē of e, the reversed sign is stabilising: if chains sampled their neighbours fairly, then
dē/d(log k) = −2(ē + 1/2), so ē → −1/2 like k^{−2}, while the spread of e around the mean is only carried along. This matches the data (the spread stays, the mean returns), and
Theorem 7 is a version of it. (Heuristic apart from Theorem 7.) So the missing step is a single statement: *the left neighbours of a chain are not a strongly biased
sample*. For the full conjecture it is needed on every chain (or on the chains of almost all records, Theorem 3), for the density version only on average.
By Theorem 9, "strongly" means at least half of the worst possible bias. I know no method that proves such a statement for a nested recursion of this kind.

Routes tried:
* **Size bounds:** give Theorems 2 to 6 and stop there, for the reason above.
* **Counting / density:** a value q can have several children, and the number of children may correlate with a(q). A small set of bad
  indices can then feed a larger one, and no bound was found that prevents this.
* **Exact structure:** runs of equal terms are copied from scale to scale (this keeps k − b_k constant), but only in part: at records
  k − b_k repeats in about 28 % of the cases, and its correlation from one k to the next is about 0.1.
* **Periodic patterns:** a pattern modulo q along a chain would need a(m_i − 1)² constant modulo q while the values change; none was found.
* **Independence of chain neighbours, measured** (`code/chain_clt.c`, all n in (N/2, N], N up to 5·10⁸): the change of e along a chain has Gaussian tails, and a standard deviation 1.17 to
  1.24 times that of independent neighbours. The neighbours look nearly independent, but this is a measurement.
* **Hostile initial data** (`code/adversary.c`): hill climbing on the starting terms made the range of the errors grow by at most 1.71 per doubling of k, below the factor 2 that a counterexample
  must sustain, and the growth stopped (0.84 to 1.11) once the choice ended. A small search; it does not show that this is impossible.
* **Changed initial data** (`code/initial.c`, 7 kinds): the ratio moves towards 1 every time. The absolute error keeps its early size, so
  any bound for e must depend on the initial data. This is evidence, not proof.

## Prior work (searched 2026-12-31 and 2027-01-01)

No proof of the conjecture was found. Partial results by others, all found *after* Theorems 1 to 8 were written down here (Theorem 9 came later), but published before:
* **Open Math Agents**, `reductions/oeis-a364197.R1.lean` (Qwert-ly, pull request of 2026-12-14, merged 2026-12-29; Lean with Mathlib): the conjecture holds if and only
  if the sequence is well defined and record jumps larger than M are rare (at most M of them below (KM)³, for each K and large M). A record jump at the first k
  is k − b_k, so this is **the same criterion as Theorem 3, form 6**. The priority is theirs. The proof also contains the step "upper bound ⇒ lower bound" (Theorem 2(a) for L = 1)
  and the fact that a record is never reflected.
* The same project, `R1.H1.R1`, `R1.H1.R2`, `R1.H2.R1` (PythonProgrammer77, 2026-12-29 and 30): further conditional criteria for well-definedness and for the record jumps.
  `proofs/oeis-a364198.R2.H1` (Aranduil): every value occurs, with n ≤ a(n)(max² + 1) (compare Theorem 1).
* The same project for the sibling A340224 (a(a−1)/2 in place of a²; para1lel, thatoneguy006, charlesbreeze): reduced to a(n+1)/a(n) → 1 (compare Theorem 3, form 4) and to a small average
  record deficit k − b_k. Both remain open there.
* **Lean4Human**, issue 2 of the publication on A364197 (2026-12-23): the limit follows from eventual validity and |a(n)² + 1 − a(j)²| ≤ ε a(j)² at each look-back; all look-backs checked to 4·10⁶.
* OEIS A364197 lists the formula as conjectured. OEIS A339929 (R. Cestnik) reports numerically that the spread of the values of a sibling tends to a constant, as seen here.

* OEIS A364198 lists the first occurrences; its published terms agree with `data/records_1e12.txt`.

Not found elsewhere: Theorems 2 (as two-sided inequalities), 4, 5, 6, 7, 9, Proposition 8, and the measurements. These may still be known; the search was not exhaustive.
I read these files' statements and comments, not every proof, and did not recompile them.
