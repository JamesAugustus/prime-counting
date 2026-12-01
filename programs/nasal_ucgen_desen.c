// nasal_ucgen_desen.c (1 Aralık 2026). Sayaçlarla n. asal, işlemcide, evren deseniyle. nasal_ucgen.c ile aynı beş adım.
// Fark iki yerde. 3, 5, 7, 11, 13 dişlilerinin kapattığı kapılar bir kez çizilir ve her pencereye kopyalanır (evren deseni,
// tek sayı sırasında boyu 15 015), öteki dişliler eskisi gibi kayar. Pencere 32 KB.
// 1. koordinat   her iş parçacığına, bir kez, her dişlinin ilk penceresinde ilk nereye düştüğü verilir
// 2. kaydırma    k ← k + G  pencere içinde (her düşüş bir kapıyı kapatır),  k ← k − L  pencere sonunda
// 3. sayım       pencerenin açık kapıları sayılır
// 4. üçgen       T[s][i] = T[s−1][2i] + T[s−1][2i+1]
// 5. iniş        n ≤ T[sol] ise sola, değilse n ← n − T[sol] ve sağa. Son pencere aynı sayaçlarla bir kez daha kurulur.
// Derleme: gcc -O2 -march=native -fopenmp nasal_ucgen_desen.c -o ucgen_desen -lm      Kullanım: ./ucgen_desen n [iş parçacığı]
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>
typedef uint64_t u64;
static double simdi(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec / 1e9; }
#ifndef L
#define L 262144u                                                 // pencere: 262 144 tek sayı, 32 KB
#endif
#define DESEN 15015u                                              // 3·5·7·11·13, evren deseninin tek sayı sırasındaki boyu
int main(int argc, char **argv) {
    u64 N = argc > 1 ? strtoull(argv[1], 0, 10) : 163; int th = argc > 2 ? atoi(argv[2]) : omp_get_max_threads();
    if (N < 6) { u64 k[] = {0, 2, 3, 5, 7, 11}; printf("%llu. asal = %llu\n", (unsigned long long)N, (unsigned long long)k[N]); return 0; }
    double t0 = simdi();
    u64 ust = (u64)(N * (log((double)N) + log(log((double)N)))) + 1000;
    u64 kok = (u64)sqrt((double)ust) + 2;
    uint32_t *G = malloc(sizeof(uint32_t) * (kok / 2 + 10)); uint32_t nG = 0;
    for (u64 k = 3; k <= kok; k += 2) { int a = 1; for (uint32_t i = 0; i < nG && (u64)G[i] * G[i] <= k; i++) if (k % G[i] == 0) { a = 0; break; } if (a) G[nG++] = (uint32_t)k; }
    u64 nseg = (ust / 2) / L + 1;
    uint32_t *say = malloc(sizeof(uint32_t) * nseg);
    double t1 = simdi();
    // evren deseni: 3, 5, 7, 11, 13 dişlilerinin kapattığı kapılar bir kez çizilir, her pencereye kopyalanır
    u64 nw = (u64)DESEN + L / 64; uint64_t *pat = calloc(nw, 8);
    for (u64 i = 0; i < (u64)DESEN * 64; i++) { u64 v = 2 * (i % DESEN) + 1; if (v % 3 == 0 || v % 5 == 0 || v % 7 == 0 || v % 11 == 0 || v % 13 == 0) pat[i >> 6] |= 1ULL << (i & 63); }
    for (u64 w = DESEN; w < nw; w++) pat[w] = pat[w - DESEN];
    uint32_t t0g = nG < 5 ? nG : 5;                                // ilk beş dişli desenin içinde
    #pragma omp parallel num_threads(th)
    {
        int id = omp_get_thread_num(), T = omp_get_num_threads();
        u64 bas = nseg * id / T, son = nseg * (id + 1) / T;       // bu iş parçacığının pencereleri
        u64 *o = malloc(sizeof(u64) * nG); uint64_t *bit = malloc(L / 8);
        u64 S = bas * L;                                          // 1. koordinat, bir kez
        for (uint32_t t = 0; t < nG; t++) { u64 p = G[t], i0 = (p * p - 1) / 2, r = (p - 1) / 2; o[t] = (S > i0 ? S + ((r + p - S % p) % p) : i0) - S; }
        for (u64 seg = bas; seg < son; seg++) {
            memcpy(bit, pat + (seg * (L / 64)) % DESEN, L / 8);
            if (seg == 0) bit[0] &= ~((1ULL << 1) | (1ULL << 2) | (1ULL << 3) | (1ULL << 5) | (1ULL << 6));   // 3, 5, 7, 11, 13 kendileri açık kalır
            for (uint32_t t = t0g; t < nG; t++) {
                u64 k = o[t], G_ = G[t];
                for (; k < L; k += G_) bit[k >> 6] |= 1ULL << (k & 63);   // 2. kaydırma: k ← k + G
                o[t] = k - L;                                             //              k ← k − L
            }
            uint32_t acik = 0; for (uint32_t w = 0; w < L / 64; w++) acik += (uint32_t)__builtin_popcountll(~bit[w]);
            say[seg] = acik;                                              // 3. sayım
        }
        free(o); free(bit);
    }
    // 4. üçgen
    u64 sev[48]; uint32_t nsev = 0; u64 **T = malloc(sizeof(u64 *) * 48); u64 n = nseg;
    T[0] = malloc(sizeof(u64) * nseg); for (u64 i = 0; i < nseg; i++) T[0][i] = say[i];
    for (;;) { sev[nsev++] = n; if (n == 1) break; u64 m = (n + 1) / 2; T[nsev] = malloc(sizeof(u64) * m);
        for (u64 i = 0; i < m; i++) T[nsev][i] = T[nsev - 1][2 * i] + (2 * i + 1 < n ? T[nsev - 1][2 * i + 1] : 0); n = m; }
    double t2 = simdi();
    // 5. iniş (sayımda 1 değeri 2'nin yerini tutar, yani açık sayısı = π)
    u64 kalan = N, idx = 0;
    if (T[nsev - 1][0] < kalan) { fprintf(stderr, "sınır yetmedi\n"); return 1; }
    for (int l = (int)nsev - 2; l >= 0; l--) { u64 sol = T[l][2 * idx]; if (kalan <= sol) idx = 2 * idx; else { kalan -= sol; idx = 2 * idx + 1; } }
    // son pencere aynı sayaçlarla bir kez daha kurulur, kalan. açık kapı okunur
    u64 S = idx * L, sonuc = 0, c = 0; uint64_t *bit = malloc(L / 8);
    memcpy(bit, pat + (idx * (L / 64)) % DESEN, L / 8);
    if (idx == 0) bit[0] &= ~((1ULL << 1) | (1ULL << 2) | (1ULL << 3) | (1ULL << 5) | (1ULL << 6));
    for (uint32_t t = t0g; t < nG; t++) {
        u64 p = G[t], i0 = (p * p - 1) / 2, r = (p - 1) / 2, k = (S > i0 ? S + ((r + p - S % p) % p) : i0) - S;
        for (; k < L; k += p) bit[k >> 6] |= 1ULL << (k & 63);
    }
    for (uint32_t w = 0; w < L / 64 && !sonuc; w++) {
        uint64_t a = ~bit[w]; u64 pc = (u64)__builtin_popcountll(a);
        if (c + pc < kalan) { c += pc; continue; }
        for (; a; a &= a - 1) if (++c == kalan) { u64 v = 2 * (S + 64ULL * w + (u64)__builtin_ctzll(a)) + 1; sonuc = v == 1 ? 2 : v; break; }
    }
    double t3 = simdi();
    printf("%llu. asal = %llu   sayım %.4f sn   toplam %.3f sn   pencere %llu, iş parçacığı %d, dişli %u, üçgen %u seviye\n",
           (unsigned long long)N, (unsigned long long)sonuc, t2 - t1, t3 - t0, (unsigned long long)nseg, th, nG, nsev);
    return 0;
}
