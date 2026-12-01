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
    if (N < 20000) {                                                  // küçük n: doğrudan dişli eleği
        u64 L = 250000; char *e = malloc(L + 1); for (u64 i = 0; i <= L; i++) e[i] = 1; e[0] = e[1] = 0;
        for (u64 i = 2; i * i <= L; i++) if (e[i]) for (u64 j = i * i; j <= L; j += i) e[j] = 0;
        u64 k = 0; sonuc = 0; for (u64 v = 2; v <= L; v++) if (e[v] && ++k == N) { sonuc = v; break; }
        free(e);
    }
    else {
        // tahmin (Cipolla), sonra π(g) sayımla, sonra aradaki küçük boşluk ÖNCEKİ ASALLARLA (dişlilerle) elenir
        double n = (double)N, l = log(n), ll = log(l);
        double tah = n * (l + ll - 1.0 + (ll - 2.0) / l - (ll * ll - 6.0 * ll + 11.0) / (2.0 * l * l));
        u64 g = (u64)tah; if (g < 3) g = 3;
        i64 c = pi_say(g);                                          // g'ye kadar kaç asal
        i64 fark = (i64)N - c;                                      // kaç asal daha (eksi ise geri)
        u64 W = (u64)((fark < 0 ? -fark : fark) * log((double)g) * 1.3) + 2000;
        u64 lo = fark > 0 ? g + 1 : (g > W ? g - W : 2), hi = fark > 0 ? g + W : g;
        u64 kok = (u64)sqrt((double)hi) + 2;
        char *ac = malloc(kok + 1); for (u64 i = 0; i <= kok; i++) ac[i] = 1;    // küçük dişliler: önceki asallar
        for (u64 i = 2; i * i <= kok; i++) if (ac[i]) for (u64 j = i * i; j <= kok; j += i) ac[j] = 0;
        char *s2 = malloc(hi - lo + 1); for (u64 i = 0; i <= hi - lo; i++) s2[i] = 1;
        for (u64 p = 2; p <= kok; p++) if (ac[p]) {                 // her önceki asal kendi katlarını işaretler
            u64 m = (lo + p - 1) / p * p; if (m < p * p) m = p * p;
            for (; m <= hi; m += p) s2[m - lo] = 0;
        }
        if (lo < 2) for (u64 v = lo; v < 2 && v <= hi; v++) s2[v - lo] = 0;
        sonuc = 0;
        if (fark > 0) { i64 k = c; for (u64 v = lo; v <= hi; v++) if (s2[v - lo] && ++k == (i64)N) { sonuc = v; break; } }
        else { i64 k = c; for (u64 v = hi; v >= lo; v--) { if (s2[v - lo]) { if (k == (i64)N) { sonuc = v; break; } k--; } if (v == lo) break; } }
        free(ac); free(s2);
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    printf("%llu. asal = %llu   süre %.4f sn\n", (unsigned long long)N, (unsigned long long)sonuc, (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) / 1e9);
    return 0;
}
