// nasal_takvim.c (30 Kasım 2026).
// Dişli zincirinin "bizim elek" hâli. Her dişli yine bir sayaçtır ama bütün dişliler her adımda dönmez:
// her dişli kendi bir sonraki sıfırının yerini (sonraki katını) tutar ve yalnız o yere gelince uyanır (takvim).
// Kapı aynı kapı: k'da uyanan dişli varsa KAPALI, yoksa AÇIK. Bölme yok, yalnız toplama (+2G).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
typedef uint64_t u64;
#define W 65536                                   // takvim halkası (yuva = (k/2) mod W), en büyük dişliden büyük olmalı
int main(int argc, char **argv) {
    long N = argc > 1 ? atol(argv[1]) : 163;
    struct timespec a, b; clock_gettime(CLOCK_MONOTONIC, &a);
    long *bas = malloc(sizeof(long) * W); for (long i = 0; i < W; i++) bas[i] = -1;   // her yuvada uyanacak dişlilerin listesi
    u64 *G = malloc(sizeof(u64) * 200000), *sonraki = malloc(sizeof(u64) * 200000); long *ileri = malloc(sizeof(long) * 200000);
    long nG = 0, bekleyen = 0;                    // bekleyen: karesi henüz gelmemiş ilk dişli
    u64 k = 3; long n = 2; u64 sonuc = N == 1 ? 2 : 3;
    G[nG++] = 3;
    while (n < N) {
        k += 2;
        while (bekleyen < nG && G[bekleyen] * G[bekleyen] == k) {      // dişli kendi karesinde devreye girer
            long i = bekleyen++; sonraki[i] = k; long y = (k / 2) % W; ileri[i] = bas[y]; bas[y] = i;
        }
        long y = (k / 2) % W, i = bas[y], kalan = -1; int kapali = 0;
        bas[y] = -1;
        while (i != -1) {                         // bu yuvadaki dişliler
            long s = ileri[i];
            if (sonraki[i] == k) { kapali = 1; sonraki[i] += 2 * G[i]; }   // diş çakıştı, sayaç bir tur ileri
            long yy = (sonraki[i] / 2) % W; ileri[i] = bas[yy]; bas[yy] = i;   // yeniden takvime
            i = s;
        }
        (void)kalan;
        if (!kapali) { n++; sonuc = k; if (G[nG - 1] * G[nG - 1] < 400000000000ULL && nG < 200000) G[nG++] = k; }
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    printf("%ld. asal = %llu   süre %.6f sn\n", N, (unsigned long long)sonuc, (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) / 1e9);
    return 0;
}
