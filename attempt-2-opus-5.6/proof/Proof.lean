/-
  The look-back recursion of OEIS A364197: a(0) = 0, a(n+1) = a(|n - a(n)^2|) + 1.
  Conjecture (R. Cestnik): a(n) ~ (3n)^(1/3).   THE CONJECTURE IS NOT PROVED HERE.

  `Rec a`      : `a` satisfies the recursion.
  `Back a`     : the recursion only looks back, a(n)^2 <= 2n (this is what "well defined" means).
  `First a k t`: `t` is the first index with the value `k` (a record).
-/
namespace LookBack

/-- Distance of two natural numbers, `|m - k|`. -/
def dist (m k : Nat) : Nat := (m - k) + (k - m)

structure Rec (a : Nat → Nat) : Prop where
  zero : a 0 = 0
  step : ∀ n, a (n + 1) = a (dist n (a n * a n)) + 1

def Back (a : Nat → Nat) : Prop := ∀ n, a n * a n ≤ 2 * n

/-- `t` is the first index with a value `≥ k`, and the value there is `k`. -/
def First (a : Nat → Nat) (k t : Nat) : Prop := a t = k ∧ ∀ z, z < t → a z < k

/-! ## Records -/

theorem parent_lt {a : Nat → Nat} (hb : Back a) (n : Nat) : dist n (a n * a n) < n + 1 := by
  have := hb n; unfold dist; omega

/-- **Record lemma.** Between two records there are at least `1 + a(t-1)^2` steps, where `a(t-1)` is the term
directly before the new record. -/
theorem record_gap {a : Nat → Nat} (hr : Rec a) (hb : Back a) {k s t : Nat} (hs : First a k s)
    (ht : First a (k + 1) t) : s + 1 + a (t - 1) * a (t - 1) ≤ t := by
  obtain ⟨hs1, hs2⟩ := hs
  obtain ⟨ht1, ht2⟩ := ht
  match t, ht1, ht2 with
  | 0, h, _ => rw [hr.zero] at h; omega
  | y + 1, h, h2 =>
    show s + 1 + a y * a y ≤ y + 1
    have hstep := hr.step y
    have hp := parent_lt hb y
    have hP : a (dist y (a y * a y)) = k := by omega
    have hsP : s ≤ dist y (a y * a y) := by
      rcases Nat.lt_or_ge (dist y (a y * a y)) s with h' | h'
      · have := hs2 _ h'; omega
      · exact h'
    have hyk : a y ≤ k := by have := h2 y (by omega); omega
    have hyy : a y * a y ≤ k * k := Nat.mul_le_mul hyk hyk
    have hbs := hb s
    have hbt := hb (y + 1)
    rw [hs1] at hbs
    rw [h] at hbt
    have he : (k + 1) * (k + 1) = k * k + 2 * k + 1 := by grind
    unfold dist at hsP
    rcases Nat.lt_or_ge y (a y * a y) with hbad | hgood
    · -- the reflected case is impossible at a record
      have : k = 0 := by omega
      subst this
      omega
    · omega

/-- Every index is at most `v (v^2+1)`, where `v` bounds the terms up to this index. -/
theorem index_bound {a : Nat → Nat} (hr : Rec a) (hb : Back a) (v : Nat) :
    ∀ n, (∀ z, z ≤ n → a z ≤ v) → n ≤ a n * (v * v + 1) := by
  intro n
  induction n using Nat.strongRecOn with
  | _ n ih =>
    intro hv
    match n, ih, hv with
    | 0, _, _ => omega
    | y + 1, ih, hv =>
      have hp := parent_lt hb y
      have h1 := ih _ hp (fun z hz => hv z (by omega))
      have h2 := hr.step y
      have h3 : a y * a y ≤ v * v := Nat.mul_le_mul (hv y (by omega)) (hv y (by omega))
      have h4 : (a (dist y (a y * a y)) + 1) * (v * v + 1) = a (dist y (a y * a y)) * (v * v + 1) + (v * v + 1) := by grind
      rw [h2, h4]
      have h5 : y ≤ dist y (a y * a y) + a y * a y := by unfold dist; omega
      omega

/-- The sequence is unbounded. -/
theorem unbounded {a : Nat → Nat} (hr : Rec a) (hb : Back a) (v : Nat) : ∃ n, v < a n := by
  refine Classical.byContradiction fun h => ?_
  have h' : ∀ z, a z ≤ v := fun z => Nat.le_of_not_lt fun hz => h ⟨z, hz⟩
  have h1 := index_bound hr hb v (v * (v * v + 1) + 1) (fun z _ => h' z)
  have h2 := Nat.mul_le_mul_right (v * v + 1) (h' (v * (v * v + 1) + 1))
  omega

/-- Every value has a first index. -/
theorem first_exists {a : Nat → Nat} (hr : Rec a) (hb : Back a) (k : Nat) : ∃ t, First a k t := by
  have key : ∀ n, k ≤ a n → ∃ t, First a k t := by
    intro n
    induction n using Nat.strongRecOn with
    | _ n ih =>
      intro hn
      by_cases h : ∃ z, z < n ∧ k ≤ a z
      · obtain ⟨z, h1, h2⟩ := h; exact ih z h1 h2
      · have h' : ∀ z, z < n → a z < k := fun z hz => Nat.lt_of_not_le fun hk => h ⟨z, hz, hk⟩
        refine ⟨n, ?_, h'⟩
        match n, hn, h' with
        | 0, hn, _ => have := hr.zero; omega
        | y + 1, hn, h' =>
          have := h' _ (parent_lt hb y)
          have := hr.step y
          omega
  obtain ⟨n, hn⟩ := unbounded hr hb k
  exact key n (by omega)

/-! ## Finite forms of the reductions in `notes.md` -/

/-- `∑_{k=1}^{K} (1 + a(t_k - 1)^2)`: the squares of the terms directly before the records. -/
def recSum (a t : Nat → Nat) : Nat → Nat
  | 0 => 0
  | K + 1 => recSum a t K + (1 + a (t (K + 1) - 1) * a (t (K + 1) - 1))

/-- **Record sum.** The first index with the value `K` is at least the record sum. -/
theorem recSum_le {a t : Nat → Nat} (hr : Rec a) (hb : Back a) (ht : ∀ k, First a k (t k)) :
    ∀ K, recSum a t K ≤ t K := by
  intro K
  induction K with
  | zero => exact Nat.zero_le _
  | succ K ih =>
    have := record_gap hr hb (ht K) (ht (K + 1))
    show recSum a t K + (1 + a (t (K + 1) - 1) * a (t (K + 1) - 1)) ≤ t (K + 1)
    omega

/-- **A lower bound gives an upper bound.** If `a ≥ l` from `s` on, the records after `s` are at least
`1 + l^2` apart. -/
theorem records_sparse {a t : Nat → Nat} (hr : Rec a) (hb : Back a) (ht : ∀ k, First a k (t k))
    {l s k : Nat} (hl : ∀ z, s ≤ z → l ≤ a z) (hs : s ≤ t k) :
    ∀ j, t k + j * (1 + l * l) ≤ t (k + j) := by
  intro j
  induction j with
  | zero => simp
  | succ j ih =>
    have h1 := record_gap hr hb (ht (k + j)) (ht (k + j + 1))
    have h2 : l ≤ a (t (k + j + 1) - 1) := hl _ (by omega)
    have h3 : l * l ≤ a (t (k + j + 1) - 1) * a (t (k + j + 1) - 1) := Nat.mul_le_mul h2 h2
    have h4 : (j + 1) * (1 + l * l) = j * (1 + l * l) + (1 + l * l) := by grind
    show t k + (j + 1) * (1 + l * l) ≤ t (k + j + 1)
    omega

/-- **Slow growth gives a lower bound** (finite form). If `a(n)^2 ≤ g (a(n+1))` for all `n`, with `g` any
function, then `m ≤ ∑_{k=1}^{a(m)} (1 + g k)`. -/
def gSum (g : Nat → Nat) : Nat → Nat
  | 0 => 0
  | K + 1 => gSum g K + (1 + g (K + 1))

theorem index_le_gSum {a g : Nat → Nat} (hr : Rec a) (hb : Back a)
    (hg : ∀ n, a n * a n ≤ g (a (n + 1))) : ∀ m, m ≤ gSum g (a m) := by
  intro m
  induction m using Nat.strongRecOn with
  | _ m ih =>
    match m, ih with
    | 0, _ => exact Nat.zero_le _
    | y + 1, ih =>
      have h1 := ih _ (parent_lt hb y)
      have h2 := hg y
      rw [hr.step y] at h2 ⊢
      have h5 : y ≤ dist y (a y * a y) + a y * a y := by unfold dist; omega
      show y + 1 ≤ gSum g (a (dist y (a y * a y))) + (1 + g (a (dist y (a y * a y)) + 1))
      omega

end LookBack
#print axioms LookBack.record_gap
#print axioms LookBack.first_exists
#print axioms LookBack.recSum_le
#print axioms LookBack.records_sparse
#print axioms LookBack.index_le_gSum
