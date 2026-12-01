// nasal_sayim.c (30 Kasım 2026).
// Asalları tek tek bulmadan SAYMAK. Tablo S[v] = "v'ye kadar kaç sayı hâlâ açık kapı" (v, x//i değerleri).
// Her dişli p sırayla tabloya bir kez dokunur, Pascal kuralına benzer bir toplama ile:
//     S[v] ← S[v] − ( S[v/p] − S[p−1] )      (v ≥ p²)
// En sonda S[x] = π(x), x'e kadar asal sayısı. Sayılanların sayısı tutulur, asallar listelenmez.
// (Bilinen yöntem: Legendre 1808, Meissel 1870, bu biçimi Lucy_Hedgehog, Project Euler forumu. Bu programda dişli diliyle yazıldı.)
// n. asal: önce tahmin g, sonra π(g) bu sayımla, kalan küçük aralık dişli eleğiyle.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
typedef int64_t i64; typedef uint64_t u64;
static i64 pi_say(u64 x) {
    if (x < 2) return 0;
    u64 r = (u64)sqrtl((long double)x); while (r * r > x) r--; while ((r + 1) * (r + 1) <= x) r++;
    i64 *kucuk = malloc(sizeof(i64) * (r + 2)), *buyuk = malloc(sizeof(i64) * (r + 2));   // S[v], v ≤ r ve v = x/i
    for (u64 v = 1; v <= r; v++) kucuk[v] = (i64)v - 1;
    for (u64 i = 1; i <= r; i++) buyuk[i] = (i64)(x / i) - 1;
    for (u64 p = 2; p <= r; p++) {
        if (kucuk[p] == kucuk[p - 1]) continue;                // p açık kapı değil, dişli değil
        i64 sp = kucuk[p - 1]; u64 p2 = p * p;
        u64 ust = r < x / p2 ? r : x / p2;
        for (u64 i = 1; i <= ust; i++) {                      // büyük v = x/i
            u64 d = i * p;
            buyuk[i] -= (d <= r ? buyuk[d] : kucuk[x / d]) - sp;
        }
        for (u64 v = r; v >= p2; v--) kucuk[v] -= kucuk[v / p] - sp;   // küçük v
    }
    i64 s = buyuk[1]; free(kucuk); free(buyuk); return s;
}
int main(int argc, char **argv) {
    u64 N = argc > 1 ? strtoull(argv[1], 0, 10) : 163;
    struct timespec a, b; clock_gettime(CLOCK_MONOTONIC, &a);
    u64 sonuc;
    if (N < 6) { u64 k[] = {0, 2, 3, 5, 7, 11}; sonuc = k[N]; }
    else {
        double n = (double)N, l = log(n), ll = log(l);
        u64 g = (u64)(n * (l + ll - 1.0 + (ll - 2.0) / l));       // tahmin, biraz aşağıda kalsın diye
        g = g > 2000 ? g - (u64)(2 * sqrt((double)g) * l) : 2;
        if (g % 2 == 0) g--;
        i64 c = pi_say(g);
        if (g < 2) { g = 1; c = 1; }                                  // 2 dışarıda kalmasın: tarama 3'ten başlıyor
        while (c >= (i64)N) { g -= (u64)(100 * l); if (g % 2 == 0) g--; c = pi_say(g); }
        // g'den sonrasını küçük dişli eleğiyle say
        u64 kok = (u64)sqrt((double)(g < 100000 ? 200000 : g) * 1.1) + 10;
        uint32_t *G = malloc(sizeof(uint32_t) * (kok / 2 + 10)); u64 nG = 0;
        for (u64 k = 3; k <= kok; k += 2) { int ac = 1; for (u64 i = 0; i < nG && (u64)G[i] * G[i] <= k; i++) if (k % G[i] == 0) { ac = 0; break; } if (ac) G[nG++] = (uint32_t)k; }
        u64 v = g + 2; sonuc = 0;
        for (;; v += 2) { int ac = 1; for (u64 i = 0; i < nG && (u64)G[i] * G[i] <= v; i++) if (v % G[i] == 0) { ac = 0; break; } if (ac && ++c == (i64)N) { sonuc = v; break; } }
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    printf("%llu. asal = %llu   süre %.4f sn\n", (unsigned long long)N, (unsigned long long)sonuc, (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) / 1e9);
    return 0;
}
