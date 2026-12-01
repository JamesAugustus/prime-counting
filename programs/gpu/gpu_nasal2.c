// gpu_nasal2.c (30 Kasım 2026). Son yöntem: Pascal koordinatlı kaydırma + ikinci üçgen.
// 1. CPU her çekirdeğe koordinatını verir: her dişlinin, çekirdeğin ilk penceresinde nerede başladığı (tek sefer).
// 2. Çekirdek kendi pencerelerini sırayla geçer, yalnız + ve −: dişlinin kalan yeri bir sonraki pencerenin başı (sayac2.comp).
// 3. Pencere sayımları ikinci üçgende toplanır: her göz alttaki iki gözün toplamı (toplam.comp).
// 4. n. asal, üçgenin tepesinden aşağı inilerek bulunur (log2 adım), son pencereyi CPU tarar.
// Kullanım: ./gpu_nasal2 10000000
#include "vk_common.h"
#include <math.h>
typedef unsigned long long u64;
int main(int argc, char **argv) {
    long N = argc > 1 ? atol(argv[1]) : 163;
    if (N < 6) { long k[] = {0, 2, 3, 5, 7, 11}; printf("%ld. asal = %ld\n", N, k[N]); return 0; }
    double t0 = simdi();
    u64 L = (u64)(N * (log((double)N) + log(log((double)N)))) + 1000;
    if (L > 4000000000ULL) { fprintf(stderr, "bu sürüm 4·10^9'a kadar\n"); return 1; }
    uint32_t kok = (uint32_t)sqrt((double)L) + 2;
    uint32_t *G = malloc(sizeof(uint32_t) * (kok / 2 + 10)); uint32_t nG = 0;
    for (uint32_t k = 3; k <= kok; k += 2) { int a = 1; for (uint32_t i = 0; i < nG && G[i] * G[i] <= k; i++) if (k % G[i] == 0) { a = 0; break; } if (a) G[nG++] = k; }
    const uint32_t PARCA = 65536;                                 // pencere: 65 536 tek sayı
    uint32_t nseg = (uint32_t)((L / 2) / PARCA + 1);
    uint32_t C = nseg < 2048 ? nseg : 2048, kac = (nseg + C - 1) / C;
    // 1. koordinatlar
    uint32_t *o = malloc(sizeof(uint32_t) * (u64)C * nG);
    for (uint32_t c = 0; c < C; c++) {
        u64 S = (u64)c * kac * PARCA;                             // çekirdeğin ilk tek sayı sırası
        for (uint32_t t = 0; t < nG; t++) {
            u64 p = G[t], i0 = (p * p - 1) / 2, r = (p - 1) / 2;  // p'nin katları tek sırada i ≡ r (mod p), ilk vuruş p²
            u64 h = S > i0 ? S + ((r + p - S % p) % p) : i0;
            o[(u64)c * nG + t] = (uint32_t)(h - S < 0xFFFFFFFFULL ? h - S : 0xFFFFFFFFULL);
        }
    }
    double t_koord = simdi() - t0;
    vk_baslat();
    Tampon tg = vk_tampon(sizeof(uint32_t) * nG, 1), to = vk_tampon(sizeof(uint32_t) * (u64)C * nG, 1);
    // ikinci üçgen seviyeleri
    uint32_t sev[40], nsev = 0; Tampon ts[40]; uint32_t n = nseg;
    for (;;) { sev[nsev] = n; ts[nsev] = vk_tampon(sizeof(uint32_t) * (n ? n : 1), 1); nsev++; if (n == 1) break; n = (n + 1) / 2; }
    Tampon *b1[3] = { &tg, &to, &ts[0] }; Boru B1 = vk_boru("sayac2.spv", 3, b1, 16);
    Boru B2[40];
    for (uint32_t l = 0; l + 1 < nsev; l++) { Tampon *b2[2] = { &ts[l], &ts[l + 1] }; B2[l] = vk_boru("toplam.spv", 2, b2, 4); }
    vk_yukle(&tg, G, sizeof(uint32_t) * nG);
    double en_iyi = 1e9;
    for (int tekrar = 0; tekrar < 4; tekrar++) {
        vk_yukle(&to, o, sizeof(uint32_t) * (u64)C * nG);       // her tekrarda koordinatlar baştan
        VkCommandBuffer cb = vk_kb_ac(); vk_damga_sifirla(cb); vk_damga(cb, 0);
        vk_boru_bagla(cb, &B1); uint32_t p1[4] = { nG, PARCA, kac, nseg }; vk_itme(cb, &B1, p1); vkCmdDispatch(cb, C, 1, 1);
        for (uint32_t l = 0; l + 1 < nsev; l++) {
            vk_bariyer(cb); vk_boru_bagla(cb, &B2[l]); uint32_t p2 = sev[l]; vk_itme(cb, &B2[l], &p2);
            vkCmdDispatch(cb, (sev[l + 1] + 255) / 256, 1, 1);
        }
        vk_damga(cb, 1); vk_kb_bitir(cb); vk_kb_gonder(cb); vk_kb_birak(cb);
        double d = vk_damga_sure(); if (tekrar && d < en_iyi) en_iyi = d;
    }
    // 4. üçgenden in
    uint32_t **lv = malloc(sizeof(uint32_t *) * nsev);
    for (uint32_t l = 0; l < nsev; l++) { lv[l] = malloc(sizeof(uint32_t) * sev[l]); vk_indir(lv[l], &ts[l], sizeof(uint32_t) * sev[l]); }
    u64 kalan = (u64)N, idx = 0;                                  // sayımda 1 değeri 2'nin yerini tutar, yani açık sayısı = π
    if (lv[nsev - 1][0] < kalan) { fprintf(stderr, "sınır yetmedi\n"); return 1; }
    for (int l = (int)nsev - 2; l >= 0; l--) {
        u64 sol = lv[l][2 * idx];
        if (kalan <= sol) idx = 2 * idx; else { kalan -= sol; idx = 2 * idx + 1; }
    }
    // son pencereyi CPU tarar: kalan. açık kapı
    u64 bas = (u64)idx * PARCA, sonuc = 0; u64 say = 0;
    for (u64 i = bas; ; i++) {
        u64 v = 2 * i + 1; int acik = 1;
        if (v == 1) acik = 1;
        else for (uint32_t t = 0; t < nG && (u64)G[t] * G[t] <= v; t++) if (v % G[t] == 0) { acik = 0; break; }
        if (acik && ++say == kalan) { sonuc = (v == 1) ? 2 : v; break; }
    }
    double t1 = simdi();
    printf("%ld. asal = %llu   kartta %.4f sn   toplam %.3f sn   pencere %u, çekirdek %u × %u pencere, dişli %u, üçgen %u seviye\n",
           N, sonuc, en_iyi, t1 - t0, nseg, C, kac, nG, nsev);
    (void)t_koord;
    return 0;
}
