# Counting primes with gears

James Augustus · ORCID [0009-0002-7286-7730](https://orcid.org/0009-0002-7286-7730) · December 2026 · version 1.0

Which number is the n-th prime, without sieving every number on the way. The counts are counted, in the shape of Pascal's rule, and the earlier primes clear the last gap in one pass. Five small C programs, each one file, with the measurements.

Türkçe [`README_TR.md`](README_TR.md)

## The idea

```
S[v] ← S[v] − ( S[v/p] − S[p − 1] )        one touch per gear p, for v ≥ p²
S[x] = π(x)
```

`S[v]` is how many numbers up to `v` still have an open gate. `v` runs only over the values `x/i`, about `2√x` of them. Every gear `p` touches the table once, with a difference of two earlier entries, the same shape as Pascal's rule. At the end `S[x]` is the number of primes up to `x`. No list of primes is kept.

For the n-th prime, first a guess `g`, then `π(g)` with this count, then the small gap that is left. That gap is cleared in one pass by the gears up to its root, since the earlier primes help the later ones.

## Measurements

Same machine (Ryzen 7 9700X, 16 threads), same question, seconds by each program's own timer, single runs, measured on 1 December 2026. primesieve 12.12 and primecount 8.1 are the referees. Every answer is the same on all sides.

| n | the n-th prime | calendar gear, 1 core | counting of counting, 1 core | primesieve, 1 core | primesieve, 16 | primecount, 1 core |
|---|---|---|---|---|---|---|
| 10⁷ | 179 424 673 | 0.656 | 0.001 |  |  |  |
| 10⁸ | 2 038 074 743 | 7.71 | 0.007 | 0.105 | 0.016 | < 0.001 |
| 10⁹ | 22 801 763 489 |  | 0.038 | 1.313 | 0.233 | 0.001 |
| 10¹⁰ | 252 097 800 623 |  | 0.208 | 17.97 | 3.02 | 0.004 |
| 10¹¹ | 2 760 727 302 517 |  | 1.177 | 262.0 | 41.25 | 0.016 |

At 10¹¹ the count on one core answers about 220 times faster than primesieve on one core, and 35 times faster than primesieve on 16. primecount on one core answers 74 times faster than the count.

The step that made it fast. The first version spent nearly all its time scanning the last gap. Clearing the gap with the earlier primes took the 10⁹-th prime from 3.39 s to 0.039 s.

Larger n, with the Meissel layer and with my own engine (leaves, wheel pattern 30 030, a counter tree over groups of 64).

| n | the n-th prime | Meissel layer, 1 core | leaf engine, 16 | primecount, 1 core | primecount, 16 |
|---|---|---|---|---|---|
| 10¹¹ | 2 760 727 302 517 | 0.206 |  | 0.016 | 0.006 |
| 10¹² | 29 996 224 275 833 | 2.160 | 0.137 | 0.064 | 0.030 |
| 10¹³ | 323 780 508 946 331 | 17.3 | 0.398 | 0.266 | 0.049 |
| 10¹⁴ | 3 475 385 758 524 527 |  | 1.972 | 1.075 | 0.156 |
| 10¹⁶ | 394 906 913 903 735 329 |  | 77.5 | 18.7 | 2.50 |

The row for 10¹⁶ was measured on 30 November 2026, as whole program time. The leaf engine varies by about 20 percent from run to run.

## What this is and what it is not

1. The race with primesieve is on one question, which number is the n-th prime. primesieve produces every prime on the way, the count does not. For listing primes primesieve remains the tool.
2. The method is known, in exactly this form. The table and its update line are the method posted by Lucy_Hedgehog in the Project Euler forum, there `S[v] -= S[v//p] - S[p-1]` with the same meaning of `S`. Behind it stands the recurrence of Legendre (1808) and the work of Meissel (1870). I came to it by asking what happens when the gear count is put inside Pascal's triangle. What is mine is that road, the language of gears and gates, and the programs. The formula is not.
3. primecount is far ahead at every size. On one core it answers the 10¹¹-th prime 74 times faster than the count (0.016 s against 1.177 s). My leaf engine on 16 threads does not reach primecount on one thread (0.398 s against 0.266 s at 10¹³), and against primecount on 16 threads it is 8 times behind at 10¹³ and 31 times at 10¹⁶. The distance grows with n. primecount uses the methods of Deléglise and Rivat and of Gourdon.
4. The leaf engine uses no library. primecount was only the referee.

## Programs

| program | what | build and run |
|---|---|---|
| [`programs/nasal_takvim.c`](programs/nasal_takvim.c) | the calendar gear, a sieve where each gear keeps its next landing | `gcc -O2 nasal_takvim.c -o takvim -lm && ./takvim 10000000` |
| [`programs/nasal_sayim_v1.c`](programs/nasal_sayim_v1.c) | counting of counting, first version | `gcc -O2 nasal_sayim_v1.c -o sayim_v1 -lm && ./sayim_v1 1000000000` |
| [`programs/nasal_sayim.c`](programs/nasal_sayim.c) | counting of counting, with the gap cleared by the earlier primes | `gcc -O2 nasal_sayim.c -o sayim -lm && ./sayim 100000000000` |
| [`programs/nasal_meissel.c`](programs/nasal_meissel.c) | the Meissel layer over the count | `gcc -O2 -fopenmp nasal_meissel.c -o meissel -lm && ./meissel 1000000000000` |
| [`programs/nasal_yaprak.c`](programs/nasal_yaprak.c) | the leaf engine, 16 threads | `gcc -O2 -march=native -fopenmp nasal_yaprak.c -o yaprak -lm && ./yaprak 10000000000000 16` |

Each program takes n and prints the n-th prime and its time. Program comments and outputs are in Turkish. The raw timing lines are in [`results/`](results/).

## License

Programs are under the MIT License (see `LICENSE`). The text is under the Creative Commons Attribution 4.0 International License (see `LICENSE-CC-BY-4.0`). Copyright (c) 2026 James Augustus.

## Status

The answers were checked against primesieve and primecount for every n in the tables, and for n = 1 … 3000. The theorems and formulas behind the gears are in [prime-theorems](https://github.com/JamesAugustus/prime-theorems), the thesis is in [prime-numbers](https://github.com/JamesAugustus/prime-numbers).
