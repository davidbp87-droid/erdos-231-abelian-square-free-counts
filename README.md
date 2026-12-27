# Erdős problem #231 — maximal/extremal abelian-square-free words (4 letters)

Finite partial result. Not a complete solution; nothing prize-eligible.
This problem is **not untouched in substance**: Keränen (1992) proved
infinite abelian-square-free words exist over four letters (four is optimal);
maximal abelian-square-free words were studied by Zimin, Korn and Bullock
(2004); Ter-Saakov–Zhang found a shortest *extremal* word over four letters,
length 12: `123421324321`; 2026 Lean/Keränen formalisation work is also
declared. Total abelian-square-free counts are OEIS A002842, listed to n = 60
(correction 2026-12-27, EPAD review kh39la) — not only known to
length 8 as a reader of the calibration sentence below might infer;
the length ≤ 8 values (4, 12, 36, 96, 264, 648, 1584, 3576) are prior
known values used as calibration, not claimed as new.

## Definitions
An abelian square is a factor xy, |x|=|y|>0, y a permutation of x.
*Maximal*: abelian-square-free and no letter extends it on left or right.
*Extremal*: abelian-square-free and inserting any letter at any position
creates an abelian square. (Different notions; shortest maximal here has
length 11, shortest extremal length 12, agreeing with Ter-Saakov–Zhang.)

## Result
Exact counts over a labelled 4-letter alphabet, lengths 1–22
(full table in `data/table.txt`): e.g. length 11: 29184 words, 72 maximal,
0 extremal; length 12: 51120, 312 maximal, 48 extremal; length 22:
10308576 words, 121704 maximal, 14976 extremal.
Examples: maximal length 11 `12132143141`; extremal length 12
`123421324321` (the known word, recovered by enumeration).

## Method
C DFS enumeration (`code/count.c`, `nice -n 10`), first letter fixed by
alphabet-permutation symmetry, counts ×4; maximality/extremality tested by
definition. Independent Python second implementation without symmetry
reduction agrees to length 13 (`code/verify.py`); negative controls and
known-word calibration included. See `logs/verify.log`, `ADVERSARIAL.md`.

## Novelty check (2026-12-26)
OEIS searched by description and by maximal/extremal value sequences
(72, 312, 792, 888, … / 48, 336, 72, 696, … / 121704 / 14976), including
b-files/Links of returned sequences: no matching sequence located.
Zenodo/DataCite and Erdős Problem a Day December 2026 searched by problem
number/topic: no record with these counts located. Negative searches are
not a priority proof.

Reproduce: `gcc -O2 -o count code/count.c && nice -n 10 ./count 22`;
`python3 code/verify.py`.

## Correction (reviewer note, Erdős Problem a Day review, 2026-12-27, submission kh39la: VERIFIED)

The total counts are OEIS A002842, listed to n = 60, not only known to
length 8. The maximal and extremal columns are the part that may be
worth keeping; the reviewer notes a second program for lengths 18–22
would finish the check (our independent Python check reaches length
13). No novelty is claimed for the total-count column. Still
finite/partial, no prize.
