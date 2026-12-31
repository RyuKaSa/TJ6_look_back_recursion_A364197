# TJ6, second attempt (Claude Opus 5.6): notes

**Outcome: the conjecture a(n) ~ (3n)^{1/3} is not proved here.** What follows are partial results, with proofs,
and an account of the routes that failed. The predictions were recorded before the attempt.

## Setting

a(0) = 0, a(n+1) = a(|n − a(n)²|) + 1. The sequence is *well defined* if a(n)² ≤ 2n for all n (then the look-back index
is at most n). This is not known. **Theorems 1 to 5 assume it**; Theorem 6 proves it for a finite range.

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
It is the weakest sufficient condition found here.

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

## Why this does not reach the conjecture

Let r = a/f. Along the chain of m, r(m) ≈ 1/avg_i r(m_i − 1)², an average over the *left neighbours* of the chain. For small
errors this is e(m) ≈ −2·avg(e + 1/2): the error is reversed and **doubled**, not contracted. Bounds that only use the size of the
error therefore get worse with n (the corridor of Theorem 6 widens like n^{2/3}).
A counterexample would need chains whose left neighbours are biased, whose own left neighbours are biased the other way, and so on.
Nothing seen in the data comes near this, but excluding it needs some independence between a chain and its neighbours.
Quantitatively: going d levels deep (neighbours of neighbours of …) gives e(m) ≈ (−2)^d · (average of e + 1/2 over the depth-d
neighbours), so an approach of this kind needs that average to be small compared with 2^{−d}. This is a heuristic, not a theorem.

Routes tried:
* **Size bounds:** give Theorems 2 to 6 and stop there, for the reason above.
* **Counting / density:** a value q can have several children, and the number of children may correlate with a(q). A small set of bad
  indices can then feed a larger one, and no bound was found that prevents this.
* **Exact structure:** runs of equal terms are copied from scale to scale (this keeps k − b_k constant), but only in part: at records
  k − b_k repeats in about 28 % of the cases, and its correlation from one k to the next is about 0.1.
* **Periodic patterns:** a pattern modulo q along a chain would need a(m_i − 1)² constant modulo q while the values change; none was found.
* **Changed initial data** (`code/initial.c`, 7 kinds): the ratio moves towards 1 every time. The absolute error keeps its early size, so
  any bound for e must depend on the initial data. This is evidence, not proof.

Prior work: OEIS A364197 (read 2026-12-31) lists the asymptotic formula as conjectured and links no proof. A web search found none.
