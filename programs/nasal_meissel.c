// nasal_meissel.c (30 Kasım 2026). Sayımın sayımının sayımı: Meissel katı.
// π(x) = φ(x, a) + a − 1 − P2(x, a),   a = π(y), y = ∛x
//   φ: ağaç (aşağı sol φ(v, a−1), aşağı sağ φ(v/p, a−1)), üç kısa yolla
//      1) küçük dişliler (2…13) için 30030'luk tekerlek tablosu
//      2) bir sonraki dişlinin karesi v'yi geçtiyse dal açılmaz: φ = 1 + π(v) − a
//      3) π(v), x^(2/3)'e kadar elek + bit sayımı tablosundan, tek adımda
//   P2 = Σ_{y < p ≤ √x} [π(x/p) − π(p) + 1]   (π'ler yine aynı tablodan: sayımın sayımı)
// n. asal: tahmin g, π(g) bu yolla, kalan boşluk önceki asallarla elenir. Kullanım: ./nasal_meissel N
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef int64_t i64; typedef uint64_t u64;
// R⁻¹ tahmini (Riemann R fonksiyonunun tersi, Newton ile). Tahmin hatası yaklaşık √x / ln x kadar asal, boşluk çok küçülür.
static long double li_(long double x) { long double L = logl(x), t = 1, s = 0; for (int k = 1; k < 400; k++) { t *= L / k; long double d = t / k; s += d; if (d < 1e-18L * s) break; } return 0.57721566490153286061L + logl(L) + s; }
static long double R_(long double x) { static const int mu[] = {0,1,-1,-1,0,-1,1,-1,0,0,1,-1,0,-1,1,1,0,-1,0,-1,0,1,1,-1,0,0,1,0,0,-1,-1,-1,0,1,1,1,0,-1,1,1,0,-1,-1,-1,0,0,1,-1,0,0,0,1,0,-1,0,1,0,1,1,-1,0,-1,1,0,0};
    long double s = 0; for (int k = 1; k < 64; k++) { long double y = powl(x, 1.0L / k); if (y < 2) break; if (mu[k]) s += mu[k] * li_(y) / k; } return s; }
static unsigned long long rinv(unsigned long long n) { long double x = (long double)n * logl((long double)n); if (x < 10) x = 10;
    for (int i = 0; i < 100; i++) { long double d = (R_(x) - (long double)n) * logl(x); x -= d; if (fabsl(d) < 0.5L) break; } return (unsigned long long)x; }

static u64 *bits; static uint32_t *onek; static u64 LIM;          // tek sayılar için asal biti ve 64'lük önek sayımı
static uint32_t *P; static long nP;                                 // asallar (√x'e kadar)
static i64 pi_t(u64 v) {                                            // π(v), v ≤ LIM
    if (v < 2) return 0; if (v < 3) return 1;
    u64 i = (v - 1) / 2;                                            // 2i+1 ≤ v olan en büyük i
    u64 w = i >> 6, b = i & 63;
    u64 m = (b == 63) ? ~0ULL : ((2ULL << b) - 1);
    return 1 + onek[w] + __builtin_popcountll(bits[w] & m);         // 1 = asal 2
}
#define NT 7
static const int PR[NT] = {2, 3, 5, 7, 11, 13, 17};
static int TEK[NT + 1]; static uint32_t *TT[NT + 1];               // tekerlek: TT[a][v mod M] = φ(v mod M, a), 510 510'a kadar
#define CV 65536
#define CA 256
static int32_t *HAF;                                                // hafıza: küçük dalların sayımı bir kez (sayımın sayımı)
static i64 phi(u64 v, long a) {
    if (a == 0) return (i64)v;
    if (v == 0) return 0;
    if (a <= NT) return (i64)(v / TEK[a]) * TT[a][TEK[a]] + TT[a][v % TEK[a]];
    if ((u64)P[a] * P[a] > v && v <= LIM) {                         // P[a] = (a+1). asal (0'dan sayılınca)
        i64 p = pi_t(v); return p > a ? 1 + p - a : 1;
    }
    if (v < CV && a < CA) { int32_t *h = &HAF[(u64)a * CV + v]; if (*h >= 0) return *h; i64 r = phi(v, a - 1) - phi(v / P[a - 1], a - 1); *h = (int32_t)r; return r; }
    return phi(v, a - 1) - phi(v / P[a - 1], a - 1);
}
static i64 pi_meissel(u64 x) {
    if (x < 100) { i64 c = 0; for (u64 k = 2; k <= x; k++) { int a = 1; for (u64 d = 2; d * d <= k; d++) if (k % d == 0) { a = 0; break; } c += a; } return c; }
    u64 y = (u64)cbrtl((long double)x); while ((y + 1) * (y + 1) * (y + 1) <= x) y++; while (y * y * y > x) y--;
    u64 r = (u64)sqrtl((long double)x); while (r * r > x) r--; while ((r + 1) * (r + 1) <= x) r++;
    LIM = x / y + 1;
    // elek: tek sayılar, 1 = asal
    u64 nw = (LIM / 2) / 64 + 2; bits = malloc(nw * 8); memset(bits, 0xFF, nw * 8); bits[0] &= ~1ULL;   // 1 asal değil
    for (u64 i = 1; ; i++) { u64 p = 2 * i + 1; if (p * p > LIM) break; if (bits[i >> 6] >> (i & 63) & 1) for (u64 j = (p * p - 1) / 2; j < nw * 64; j += p) bits[j >> 6] &= ~(1ULL << (j & 63)); }
    u64 son = (LIM - 1) / 2;                                        // son geçerli sıra
    for (u64 j = son + 1; j < nw * 64; j++) bits[j >> 6] &= ~(1ULL << (j & 63));
    onek = malloc(nw * 4); uint32_t t = 0; for (u64 w = 0; w < nw; w++) { onek[w] = t; t += __builtin_popcountll(bits[w]); }
    // asallar √x'e kadar
    P = malloc(sizeof(uint32_t) * (r / 2 + 100)); nP = 0; P[nP++] = 2;
    for (u64 i = 1; 2 * i + 1 <= r + 1000 && 2 * i + 1 <= LIM; i++) if (bits[i >> 6] >> (i & 63) & 1) P[nP++] = (uint32_t)(2 * i + 1);
    long a = (long)pi_t(y);
    i64 f = phi(x, a);
    i64 p2 = 0; for (long i = a; i < nP && P[i] <= r; i++) { u64 p = P[i]; p2 += pi_t(x / p) - pi_t(p) + 1; }
    free(bits); free(onek); free(P);
    return f + a - 1 - p2;
}
int main(int argc, char **argv) {
    // tekerlek tabloları
    TEK[0] = 1; for (int a = 1; a <= NT; a++) TEK[a] = TEK[a - 1] * PR[a - 1];
    for (int a = 1; a <= NT; a++) { int M = TEK[a]; TT[a] = malloc(sizeof(uint32_t) * (M + 1)); int c = 0; TT[a][0] = 0;
        for (int v = 1; v <= M; v++) { int ok = 1; for (int q = 0; q < a; q++) if (v % PR[q] == 0) { ok = 0; break; } c += ok; TT[a][v] = (uint32_t)c; } }
    HAF = malloc(sizeof(int32_t) * (u64)CA * CV); memset(HAF, 0xFF, sizeof(int32_t) * (u64)CA * CV);
    if (argc > 2 && argv[1][0] == 'p') { u64 x = strtoull(argv[2], 0, 10); struct timespec s, e; clock_gettime(CLOCK_MONOTONIC, &s);
        i64 v = pi_meissel(x); clock_gettime(CLOCK_MONOTONIC, &e); printf("π(%llu) = %lld   %.4f sn\n", (unsigned long long)x, (long long)v, (e.tv_sec - s.tv_sec) + (e.tv_nsec - s.tv_nsec) / 1e9); return 0; }
    u64 N = argc > 1 ? strtoull(argv[1], 0, 10) : 163;
    struct timespec a0, b0; clock_gettime(CLOCK_MONOTONIC, &a0);
    u64 sonuc = 0;
    if (N < 20000) { u64 L = 250000; char *e = malloc(L + 1); memset(e, 1, L + 1); e[0] = e[1] = 0;
        for (u64 i = 2; i * i <= L; i++) if (e[i]) for (u64 j = i * i; j <= L; j += i) e[j] = 0;
        u64 k = 0; for (u64 v = 2; v <= L; v++) if (e[v] && ++k == N) { sonuc = v; break; } }
    else {
        double n = (double)N, l = log(n), ll = log(l);
        u64 g = rinv(N); (void)l; (void)ll;
        i64 c = pi_meissel(g), fark = (i64)N - c;
        u64 W = (u64)((fark < 0 ? -fark : fark) * log((double)g) * 1.3) + 2000;
        u64 lo = fark > 0 ? g + 1 : g - W, hi = fark > 0 ? g + W : g;
        u64 kok = (u64)sqrt((double)hi) + 2; char *ac = malloc(kok + 1); memset(ac, 1, kok + 1);
        for (u64 i = 2; i * i <= kok; i++) if (ac[i]) for (u64 j = i * i; j <= kok; j += i) ac[j] = 0;
        char *s2 = malloc(hi - lo + 1); memset(s2, 1, hi - lo + 1);
        for (u64 p = 2; p <= kok; p++) if (ac[p]) { u64 m = (lo + p - 1) / p * p; if (m < p * p) m = p * p; for (; m <= hi; m += p) s2[m - lo] = 0; }
        if (fark > 0) { i64 k = c; for (u64 v = lo; v <= hi; v++) if (s2[v - lo] && ++k == (i64)N) { sonuc = v; break; } }
        else { i64 k = c; for (u64 v = hi; v >= lo; v--) { if (s2[v - lo]) { if (k == (i64)N) { sonuc = v; break; } k--; } if (v == lo) break; } }
    }
    clock_gettime(CLOCK_MONOTONIC, &b0);
    printf("%llu. asal = %llu   süre %.4f sn\n", (unsigned long long)N, (unsigned long long)sonuc, (b0.tv_sec - a0.tv_sec) + (b0.tv_nsec - a0.tv_nsec) / 1e9);
    return 0;
}
