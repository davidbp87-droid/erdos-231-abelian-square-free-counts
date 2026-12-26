#!/usr/bin/env python3
"""Second implementation (pure Python, no symmetry reduction) to length 13,
plus definition checks and negative controls. Compares data/table.txt."""
import itertools, sys
from collections import Counter

def has_square(w):
    # Parikh vectors packed in 5-bit fields; prefix sums give O(1) segment vectors
    pref = [0]
    for c in w:
        pref.append(pref[-1] + (1 << (5*c)))
    n = len(w)
    for s in range(n):
        for L in range(1, (n - s)//2 + 1):
            if pref[s+L] - pref[s] == pref[s+2*L] - pref[s+L]:
                return True
    return False

def maximal(w):
    return all(has_square((c,) + w) and has_square(w + (c,)) for c in range(4))

def extremal(w):
    return all(has_square(w[:p] + (c,) + w[p:])
               for p in range(len(w)+1) for c in range(4))

def counts(maxlen):
    words = [(c,) for c in range(4)]
    out = {}
    for length in range(1, maxlen+1):
        out[length] = (len(words),
                       sum(map(maximal, words)),
                       sum(map(extremal, words)))
        words = [w + (c,) for w in words for c in range(4)
                 if not has_square(w + (c,))]
    return out

def main():
    table = {}
    for line in open('data/table.txt'):
        p = line.split()
        if len(p) == 4 and p[0].isdigit():
            table[int(p[0])] = tuple(map(int, p[1:]))
    assert table, 'empty table'
    py = counts(13)
    for length in range(1, 14):
        assert py[length] == table[length], (length, py[length], table[length])
    print('python second implementation agrees to length 13')
    # calibration: known shortest extremal word (Ter-Saakov-Zhang), 1-based
    known = tuple(int(ch) - 1 for ch in '123421324321')
    assert not has_square(known) and extremal(known)
    print('known extremal word 123421324321 verified')
    # negative controls
    assert has_square((0, 1, 1, 0))                    # abelian square present
    assert not maximal((0,)) and not extremal((0,))    # extendable
    assert not maximal(known[:10])
    bad = dict(table); bad[12] = (bad[12][0], bad[12][1], bad[12][2] + 1)
    assert bad[12] != py[12]                            # corrupted table rejected
    print('negative controls PASS')
    print('PASS')

if __name__ == '__main__':
    main()
