# Counting primes with gears

James Augustus · ORCID [0009-0002-7286-7730](https://orcid.org/0009-0002-7286-7730) · December 2026 · version 1.0

Which number is the n-th prime. First my own method, gears as counters that only add and take back, running on a graphics card (GPU), with the counts gathered in a second triangle. Then, for comparison, the known shortcut that counts without sieving, and how far ahead the best program is. Small programs, each one file, with the measurements.

Türkçe [`README_TR.md`](README_TR.md)

[![The n-th prime with counters](https://raw.githubusercontent.com/JamesAugustus/prime-numbers/main/figures/cards/EN/10_nth_prime_with_counters.png)](#my-method)

## My method

Every prime is a gear, and every gear is a counter that only adds and takes back. The counters run either on a graphics card or on the processor, and the counts meet in a second triangle. The results are given separately below.

```
1. coordinate   each core is told, once, where every gear G first lands in its first window
                G is a gear, a prime up to the root.  L is the length of a window.  k is where the gear lands next
2. slide        k ← k + G        inside the window, each landing closes a gate
                k ← k − L        at its end, what is left is the start in the next window
3. count        the open gates of the window are counted
4. triangle     T[s][i] = T[s−1][2i] + T[s−1][2i+1]      every cell is the sum of the two below it
5. descent      n ≤ T[left]  go left,   otherwise  n ← n − T[left]  and go right        T[left] is the left child, T[s−1][2i]
```

Inside a window there is no division and no multiplication. The n-th prime is read by walking down the triangle, and only the last window is scanned number by number.

Measured on 1 December 2026, seconds, the counting itself by each program's own timer. The machine is a Ryzen 7 9700X (8 cores, 16 threads) with a Radeon RX 9060 XT 16 GB. primesieve 12.12 is the referee.

| n | the n-th prime | my method, graphics card | my method, processor, 16 threads | my method, processor, 1 thread | primesieve, 1 thread | primesieve, 16 threads |
|---|---|---|---|---|---|---|
| 10⁷ | 179 424 673 | 0.0076 | 0.016 | 0.067 | 0.006 | 0.002 |
| 10⁸ | 2 038 074 743 | 0.086 | 0.115 | 0.872 | 0.105 | 0.016 |
| 10⁹ | 22 801 763 489 |  | 1.49 | 12.20 | 1.318 | 0.224 |

The gain is the method, not the speed. The same counters run on the graphics card and on the processor, and inside a window there is no division and no multiplication. In speed the graphics card is level with primesieve on one thread and about 5 times behind primesieve on 16 threads. On the processor my method is about 8 times behind primesieve at the same thread count. The graphics card version reaches primes up to 4·10⁹. Starting the graphics card costs about a third of a second, so for one question the processor version finishes first (0.128 s against 0.424 s for the whole program at 10⁸).

The gears are the primes up to the root, and they are found first. The triangle is small. Its leaves are the windows, not the numbers, 16 277 of them at 10⁸, about 250 KB with all levels. Each core holds one window of 8 KB.

### The same counters with the wheel pattern 30 030

Two more pieces of my own work make the same method about 2 to 2.7 times faster. The gates closed by the five smallest gears, 3, 5, 7, 11 and 13, are drawn once as a pattern and copied into every window, so those gears never turn again. The window is 32 KB, and the last window is read with the same counters instead of number by number.

| n | with the pattern, 16 threads | with the pattern, 1 thread | primesieve, 1 thread | primesieve, 16 threads |
|---|---|---|---|---|
| 10⁷ | 0.008 | 0.027 | 0.006 | 0.002 |
| 10⁸ | 0.056 | 0.336 | 0.105 | 0.016 |
| 10⁹ | 0.66 | 4.56 | 1.318 | 0.224 |

At equal thread count primesieve is still about 3 times ahead, where it was 8. Copying a pattern of the small primes into the window is the known pre-sieve.

What is known in it. Sieving in windows is the segmented sieve, and a tree of sums walked from the top is a known structure. The arrangement here, coordinates handed out once, counters that only add and take back, and the counts gathered in a triangle on the card, was not found in the sources I read. It may be known.

## The known shortcut, for comparison

Counting without sieving. This formula is not mine, see point 2 below.

```
S[v] ← S[v] − ( S[v/p] − S[p − 1] )        one touch per gear p, for v ≥ p²
S[x] = π(x)
```

`S[v]` is how many numbers up to `v` still have an open gate. For the n-th prime, first a guess `g`, then `π(g)` with this count, then the small gap that is left, cleared in one pass by the gears up to its root.

| n | the n-th prime | calendar gear, 1 core | counting of counting, 1 core | primesieve, 1 core | primesieve, 16 | primecount, 1 core |
|---|---|---|---|---|---|---|
| 10⁷ | 179 424 673 | 0.656 | 0.001 |  |  |  |
| 10⁸ | 2 038 074 743 | 7.71 | 0.007 | 0.105 | 0.016 | < 0.001 |
| 10⁹ | 22 801 763 489 |  | 0.038 | 1.313 | 0.233 | 0.001 |
| 10¹⁰ | 252 097 800 623 |  | 0.208 | 17.97 | 3.02 | 0.004 |
| 10¹¹ | 2 760 727 302 517 |  | 1.177 | 262.0 | 41.25 | 0.016 |

At 10¹¹ the count on one core answers about 220 times faster than primesieve on one core, and 35 times faster than primesieve on 16. primecount on one core answers 74 times faster than the count. Clearing the last gap with the earlier primes took the 10⁹-th prime from 3.39 s to 0.039 s.

Larger n, with the Meissel layer and with my own engine (leaves, wheel pattern 30 030, a counter tree over groups of 64).

| n | the n-th prime | Meissel layer, 1 core | leaf engine, 16 | primecount, 1 core | primecount, 16 |
|---|---|---|---|---|---|
| 10¹¹ | 2 760 727 302 517 | 0.206 |  | 0.016 | 0.006 |
| 10¹² | 29 996 224 275 833 | 2.160 | 0.089 | 0.064 | 0.013 |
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
| [`programs/nasal_ucgen.c`](programs/nasal_ucgen.c) | my method on the processor, the same five steps | `gcc -O2 -march=native -fopenmp nasal_ucgen.c -o ucgen -lm && ./ucgen 100000000 16` |
| [`programs/nasal_ucgen_desen.c`](programs/nasal_ucgen_desen.c) | my method on the processor with the wheel pattern 30 030, its fastest form | `gcc -O2 -march=native -fopenmp nasal_ucgen_desen.c -o ucgen_desen -lm && ./ucgen_desen 100000000 16` |
| [`programs/gpu/`](programs/gpu/) | my method on the graphics card (Vulkan), `gpu_nasal2.c` with the kernels `sayac2.comp` and `toplam.comp` | `glslc -O --target-env=vulkan1.2 sayac2.comp -o sayac2.spv && glslc -O --target-env=vulkan1.2 toplam.comp -o toplam.spv && gcc -O2 gpu_nasal2.c -o gpu_nasal2 -lvulkan -lm && ./gpu_nasal2 100000000` |
| [`programs/nasal_takvim.c`](programs/nasal_takvim.c) | the calendar gear, a sieve where each gear keeps its next landing | `gcc -O2 nasal_takvim.c -o takvim -lm && ./takvim 10000000` |
| [`programs/nasal_sayim_v1.c`](programs/nasal_sayim_v1.c) | counting of counting, first version | `gcc -O2 nasal_sayim_v1.c -o sayim_v1 -lm && ./sayim_v1 1000000000` |
| [`programs/nasal_sayim.c`](programs/nasal_sayim.c) | counting of counting, with the gap cleared by the earlier primes | `gcc -O2 nasal_sayim.c -o sayim -lm && ./sayim 100000000000` |
| [`programs/nasal_meissel.c`](programs/nasal_meissel.c) | the Meissel layer over the count | `gcc -O2 -fopenmp nasal_meissel.c -o meissel -lm && ./meissel 1000000000000` |
| [`programs/nasal_yaprak.c`](programs/nasal_yaprak.c) | the leaf engine, 16 threads | `gcc -O2 -march=native -fopenmp nasal_yaprak.c -o yaprak -lm && ./yaprak 10000000000000 16` |

Each program takes n and prints the n-th prime and its time. Program comments and outputs are in Turkish. The raw timing lines are in [`results/`](results/).

## Pictures

The two cards of this work, my method and the known shortcut, are kept with the other formula cards in [prime-numbers/figures/cards](https://github.com/JamesAugustus/prime-numbers/tree/main/figures/cards), in English and in Turkish.

## License

Programs are under the MIT License (see `LICENSE`). The text is under the Creative Commons Attribution 4.0 International License (see `LICENSE-CC-BY-4.0`). Copyright (c) 2026 James Augustus.

## Status

The answers were checked against primesieve and primecount for every n in the tables, and for n = 1 … 3000. The theorems and formulas behind the gears are in [prime-theorems](https://github.com/JamesAugustus/prime-theorems), the thesis is in [prime-numbers](https://github.com/JamesAugustus/prime-numbers).
