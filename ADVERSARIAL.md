# Adversarial checks — #231
- Second implementation: pure-Python enumeration, no symmetry reduction,
  definition-level maximal/extremal tests; agrees with C table to length 13
  (all three columns). Lengths 14–22 rely on the C DFS.
- Symmetry risk: fixing first letter and multiplying by 4 is valid because
  alphabet permutations act freely on words using ≥1 letter and preserve
  all three properties; Python check without reduction covers this to 13.
- Calibration: counts to length 8 match prior published values; extremal
  length-12 example recovered is exactly the known 123421324321; no
  extremal word below length 12 (consistent with shortest-extremal claim).
- Negative controls: word containing an abelian square rejected;
  extendable words not maximal/extremal; corrupted table entry rejected.
- Terminology trap avoided: maximal ≠ extremal (lengths 11 vs 12).
- Not proved: counts beyond length 22; anything about the general problem.
