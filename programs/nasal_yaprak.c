// nasal_yaprak.c (30 Kasım 2026).
// Kütüphane yok. Sayım bizim: dişli parçaları + yapraklar, bütün çekirdeklerde. Tahmin R⁻¹, kalan boşluk önceki asallarla.
// Derleme: gcc -O2 -march=native -fopenmp nasal_yaprak.c -lm.  π(x) için: ./nasal_yaprak 0 16 x
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>
typedef uint64_t u64; typedef int64_t i64;
// R⁻¹ tahmini (Riemann R fonksiyonunun tersi, Newton ile). Tahmin hatası yaklaşık √x / ln x kadar asal, boşluk çok küçülür.
static long double li_(long double x) { long double L = logl(x), t = 1, s = 0; for (int k = 1; k < 400; k++) { t *= L / k; long double d = t / k; s += d; if (d < 1e-18L * s) break; } return 0.57721566490153286061L + logl(L) + s; }
static long double R_(long double x) { static const int mu[] = {0,1,-1,-1,0,-1,1,-1,0,0,1,-1,0,-1,1,1,0,-1,0,-1,0,1,1,-1,0,0,1,0,0,-1,-1,-1,0,1,1,1,0,-1,1,1,0,-1,-1,-1,0,0,1,-1,0,0,0,1,0,-1,0,1,0,1,1,-1,0,-1,1,0,0};
    long double s = 0; for (int k = 1; k < 64; k++) { long double y = powl(x, 1.0L / k); if (y < 2) break; if (mu[k]) s += mu[k] * li_(y) / k; } return s; }
static unsigned long long rinv(unsigned long long n) { long double x = (long double)n * logl((long double)n); if (x < 10) x = 10;
    for (int i = 0; i < 100; i++) { long double d = (R_(x) - (long double)n) * logl(x); x -= d; if (fabsl(d) < 0.5L) break; } return (unsigned long long)x; }
// ---- bizim sayım motoru: dişli parçaları ve yapraklar (tamamen kendi kodumuz, kütüphane yok) ----
// π(x) = φ(x, a) + a − 1 − P2,   a = π(y),  y = α·∛x,  z = x / y
// φ(x, a) = Σ_{n ≤ y} μ(n)·⌊x/n⌋  (sıradan yapraklar, doğrudan)
//         + Σ −μ(m)·φ(x/(p·m), b)  (özel yapraklar, p = p_{b+1}, y/p < m ≤ y, m'nin en küçük asalı p'den büyük)
// Özel yapraklar [1, z] sayı doğrusunun parçalarında okunur. Her parçada dişliler sırayla döner (p_1, p_2, …),
// her dişliden sonra o dişliye düşen yapraklar parçadaki açık sayı sayacından okunur (Fenwick sayacı).
// Kolay yapraklar (v < p_{b+1}²) yalnız asal sayısından okunur, φ(v, b) = 1 + π(v) − b. P2 de aynı parçalarda.
// Parçalar çekirdeklere dağıtılır, her parça "önceki parçalar ne kadar saydı" bilgisini sonra birleştirmede alır.
#define SEG (1u << 19)
static u64 X, Y, Z, SQX; static long A, nP; static uint32_t *P, *PIY, *LPF; static int8_t *MU;
static u64 isq(u64 n) { u64 r = (u64)sqrtl((long double)n); while (r * r > n) r--; while ((r + 1) * (r + 1) <= n) r++; return r; }
static u64 icb(u64 n) { u64 r = (u64)cbrtl((long double)n); while (r * r * r > n) r--; while ((r + 1) * (r + 1) * (r + 1) <= n) r++; return r; }
typedef struct { i64 *cnt, *ls, *ms; long bact; i64 eL, eC, p2L, p2C, spr; uint64_t *sv; int32_t *pc, *fw; } Out;
#define NC 6
static const u64 KAD[NC + 1] = {1, 2, 6, 30, 210, 2310, 30030};                       // kadran: ilk b dişlinin çarpımı
static uint32_t *KT[NC + 1]; static uint8_t *DESEN;                                     // KT[b][r] = φ(r, b), DESEN = 13'e kadar dişlilere düşmeyenler
static void kadran_kur(void) { const int pr[NC] = {2, 3, 5, 7, 11, 13};
    for (int b = 1; b <= NC; b++) { u64 M = KAD[b]; KT[b] = malloc(4 * (M + 1)); uint32_t c = 0; KT[b][0] = 0;
        for (u64 r = 1; r <= M; r++) { int ok = 1; for (int i = 0; i < b; i++) if (r % pr[i] == 0) { ok = 0; break; } c += ok; KT[b][r] = c; } }
    DESEN = malloc(KAD[NC]); for (u64 r = 0; r < KAD[NC]; r++) DESEN[r] = (uint8_t)(KT[NC][r ? r : KAD[NC]] - KT[NC][r ? r - 1 : KAD[NC] - 1]); }
#define PWN 15015                                                                       // 30 030 · 64 bit = 15 015 kelimede desen kendini tekrar eder
static uint64_t PW[PWN];
static void desen_kelime(void) { for (u64 j = 0; j < (u64)PWN * 64; j++) if (DESEN[(1 + j) % KAD[NC]]) PW[j >> 6] |= 1ULL << (j & 63); }
static inline i64 phi_kad(u64 v, int b) { u64 M = KAD[b]; return (i64)(v / M) * KT[b][M] + KT[b][v % M]; }
static long ust(u64 v) { long lo = 0, hi = nP; while (lo < hi) { long m = (lo + hi + 1) / 2; if (P[m] <= v) lo = m; else hi = m - 1; } return lo; } // π(v), v ≤ L
static void parca(u64 low, u64 high, Out *o) {
    u64 n = high - low, NW = (n + 63) / 64; uint64_t *sv = o->sv; int32_t *pc = o->pc, *fw = o->fw;
    o->eL = o->eC = o->p2L = o->p2C = 0;
    // sayaç parçası kadran deseniyle hazır başlar: 2 … 13 dişlilerinin katları zaten kapalı
    { u64 w0 = ((low - 1) % ((u64)PWN * 64)) / 64; for (u64 w = 0; w < NW; w++) { sv[w] = PW[w0]; if (++w0 == PWN) w0 = 0; }
      if (n & 63) sv[NW - 1] &= (1ULL << (n & 63)) - 1; }
    if (low == 1) sv[0] |= 1;
    for (u64 w = 1; w <= NW; w++) fw[w] = __builtin_popcountll(sv[w - 1]);              // sayaç ağacı 64'lük gruplar üstünde
    for (u64 w = 1; w <= NW; w++) { u64 j = w + (w & -w); if (j <= NW) fw[j] += fw[w]; }
    i64 rem = 0; for (u64 w = 0; w < NW; w++) rem += __builtin_popcountll(sv[w]);
    long bact = 0; while (bact + 1 <= A - 1 && (u64)P[bact + 2] * P[bact + 2] < high) bact++; o->bact = bact;
    // 1. geçiş: dişliler sırayla döner, zor yapraklar (v ≥ p_{b+1}²) sayaçtan okunur
    for (long b = 1; b <= A - 1; b++) {
        u64 q = P[b + 1], qq = q * q;
        if (b > NC && b > bact) break;
        if (b <= NC) { o->cnt[b] = 0; o->ls[b] = 0; o->ms[b] = 0; }
        else { u64 p = P[b], s = (low + p - 1) / p * p; if (!(s & 1)) s += p;                 // dişli p_b, yalnız tek katlarda
            for (u64 j = s; j < high; j += 2 * p) { u64 k = j - low, w = k >> 6, bt = 1ULL << (k & 63);
                if (sv[w] & bt) { sv[w] &= ~bt; rem--; for (u64 t = w + 1; t <= NW; t += t & -t) fw[t]--; } }
            o->cnt[b] = rem; o->ls[b] = 0; o->ms[b] = 0; }
        int gen = q > UINT64_MAX / high;
        u64 mlo = Y / q, t2 = gen ? (u64)((unsigned __int128)X / ((unsigned __int128)q * high)) : X / (q * high); if (t2 > mlo) mlo = t2; mlo++;
        u64 mhi = gen ? (u64)((unsigned __int128)X / ((unsigned __int128)q * low)) : X / (q * low); if (mhi > Y) mhi = Y;
        if (b > NC) { u64 zm = X / qq / q; if (mhi > zm) mhi = zm; }                         // yalnız zor yapraklar
        if (mlo > mhi) continue;
        #define ZOR(v, cc) do { u64 v_ = (v); i64 c_ = (cc); \
            if (b <= NC) o->eL += c_ * phi_kad(v_, (int)b); \
            else { u64 k_ = v_ - low, w_ = k_ >> 6, r_ = k_ & 63; i64 s_ = __builtin_popcountll(sv[w_] & (r_ == 63 ? ~0ULL : ((1ULL << (r_ + 1)) - 1))); \
                for (u64 t = w_; t > 0; t -= t & -t) s_ += fw[t]; o->ls[b] += c_ * s_; o->ms[b] += c_; } } while (0)
        if (qq <= Y) { for (u64 m = mlo; m <= mhi; m++) if (MU[m] && LPF[m] > q) ZOR(X / (q * m), -MU[m]); }
        else { if (mlo <= q) mlo = q + 1; for (long i = PIY[mlo - 1] + 1; i <= (long)PIY[mhi]; i++) ZOR(X / (q * P[i]), 1); }
    }
    // 2. sayaçta kalanlar = bu parçanın asalları (eksik dişliler de dönünce)
    for (long b = (bact > NC ? bact : NC) + 1; b <= nP && (u64)P[b] * P[b] < high; b++) { u64 p = P[b], s = (low + p - 1) / p * p; if (!(s & 1)) s += p;
        for (u64 j = s; j < high; j += 2 * p) { u64 k = j - low; sv[k >> 6] &= ~(1ULL << (k & 63)); } }
    if (low == 1) sv[0] &= ~1ULL;
    for (long i = 1; i <= nP && P[i] < high && ((u64)P[i] * P[i] < high || i <= NC); i++) if (P[i] >= low) { u64 k = P[i] - low; sv[k >> 6] |= 1ULL << (k & 63); }
    { int32_t c = 0; for (u64 w = 0; w < NW; w++) { pc[w] = c; c += __builtin_popcountll(sv[w]); } o->spr = c; }
    #define PCS(k) (pc[(k) >> 6] + __builtin_popcountll(sv[(k) >> 6] & (((k) & 63) == 63 ? ~0ULL : ((1ULL << (((k) & 63) + 1)) - 1))))
    { u64 a0 = X / high, a1 = X / low; if (a0 < Y) a0 = Y; if (a1 > SQX) a1 = SQX;      // P2: y < p ≤ √x, x/p bu parçada
      if (a0 < a1) for (long i = ust(a0) + 1, e = ust(a1); i <= e; i++) { u64 v = X / P[i]; o->p2L += PCS(v - low); o->p2C++; } }
    // 3. geçiş: kolay yapraklar (v < p_{b+1}²), φ(v, b) = 1 + π(v) − b
    for (long b = NC + 1; b <= A - 1; b++) {
        u64 q = P[b + 1], qq = q * q; int gen = q > UINT64_MAX / high;
        u64 mlo = Y / q, t2 = gen ? (u64)((unsigned __int128)X / ((unsigned __int128)q * high)) : X / (q * high); if (t2 > mlo) mlo = t2;
        u64 zm = X / qq / q; if (zm > mlo) mlo = zm; mlo++;
        u64 mhi = gen ? (u64)((unsigned __int128)X / ((unsigned __int128)q * low)) : X / (q * low); if (mhi > Y) mhi = Y;
        if (mlo > mhi) continue;
        #define KOLAY(v, cc) do { u64 v_ = (v); i64 c_ = (cc); if (v_ < P[b]) o->eL += c_; else { o->eL += c_ * (1 - b + PCS(v_ - low)); o->eC += c_; } } while (0)
        if (qq <= Y) { for (u64 m = mlo; m <= mhi; m++) if (MU[m] && LPF[m] > q) KOLAY(X / (q * m), -MU[m]); }
        else { if (mlo <= q) mlo = q + 1; if (mlo > mhi) continue; for (long i = PIY[mlo - 1] + 1; i <= (long)PIY[mhi]; i++) KOLAY(X / (q * P[i]), 1); }
    }
}
static double ALFA = 0; static int TH = 16;
static i64 pi_yaprak(u64 x) {
    if (x < 100000) { i64 c = 0; for (u64 v = 2; v <= x; v++) { int ok = 1; for (u64 d = 2; d * d <= v; d++) if (v % d == 0) { ok = 0; break; } c += ok; } return c; }
    X = x; SQX = isq(x); u64 cb = icb(x); double al = ALFA > 0 ? ALFA : fmax(1.0, 2.0 + (log10((double)x) - 12.0) * 0.8);   // ölçümle ayarlandı
    Y = (u64)(al * cb); if (Y < cb) Y = cb; if (Y > SQX) Y = SQX; Z = X / Y;
    u64 L = SQX; if (Y > L) L = Y; u64 sz = isq(Z) + 1; if (sz > L) L = sz; L += 2;
    uint8_t *e = calloc(L + 1, 1); P = malloc(sizeof(uint32_t) * (u64)(1.3 * L / log((double)L) + 64)); nP = 0; P[0] = 0;
    for (u64 i = 2; i <= L; i++) if (!e[i]) { P[++nP] = (uint32_t)i; if (i * i <= L) for (u64 j = i * i; j <= L; j += i) e[j] = 1; }
    P[nP + 1] = UINT32_MAX; free(e);
    MU = malloc(Y + 1); LPF = malloc(sizeof(uint32_t) * (Y + 1)); PIY = malloc(sizeof(uint32_t) * (Y + 1));
    for (u64 i = 0; i <= Y; i++) { MU[i] = 1; LPF[i] = 0; }
    for (long i = 1; i <= nP && P[i] <= Y; i++) { u64 p = P[i]; for (u64 j = p; j <= Y; j += p) { if (!LPF[j]) LPF[j] = (uint32_t)p; MU[j] = -MU[j]; } for (u64 j = p * p; j <= Y; j += p * p) MU[j] = 0; }
    LPF[1] = UINT32_MAX; { uint32_t c = 0; for (u64 i = 0; i <= Y; i++) { if (i >= 2 && LPF[i] == i) c++; PIY[i] = c; } }
    A = PIY[Y]; if (!KT[1]) { kadran_kur(); desen_kelime(); }
    i64 S = 0; for (u64 n = 1; n <= Y; n++) if (MU[n]) S += MU[n] * (i64)(X / n);              // sıradan yapraklar
    for (u64 m = Y / 2 + 1; m <= Y; m++) if ((m & 1) && MU[m]) S += -MU[m] * (i64)(X / (2 * m)); // dişli 2'nin yaprakları
    int KP = TH * 4; Out *o = calloc(KP, sizeof(Out));
    for (int t = 0; t < KP; t++) { o[t].cnt = calloc(A + 2, 8); o[t].ls = calloc(A + 2, 8); o[t].ms = calloc(A + 2, 8);
        o[t].sv = malloc(SEG / 8 + 8); o[t].pc = malloc(4 * (SEG / 64 + 2)); o[t].fw = malloc(4 * (SEG / 64 + 2)); }
    i64 *fp = calloc(A + 2, 8), Pon = 0, P2 = 0; long bdone = 0;
    u64 *PL = malloc(8 * (KP + 1)), sira = 1;                                           // parça sınırları: başta küçük, sonra büyür
    while (sira <= Z) {
        for (int t = 0; t <= KP; t++) { PL[t] = sira; if (sira <= Z) { u64 boy = (sira / 8) & ~63ULL; if (boy < 4096) boy = 4096; if (boy > SEG) boy = SEG; sira += boy; if (sira > Z + 1) sira = Z + 1; if (t < KP && sira > Z) { PL[t + 1] = sira; for (int u = t + 2; u <= KP; u++) PL[u] = sira; break; } } }
        sira = PL[KP];
        #pragma omp parallel for schedule(dynamic, 1) num_threads(TH)
        for (int t = 0; t < KP; t++) { u64 l = PL[t], h = PL[t + 1]; if (l >= h) { o[t].bact = -1; continue; } parca(l, h, &o[t]); }
        for (int t = 0; t < KP; t++) { if (o[t].bact < 0) break; u64 l = PL[t];   // birleştirme: önceki parçaların sayımı
            S += o[t].eL + o[t].eC * Pon; P2 += o[t].p2L + o[t].p2C * Pon;
            for (long b = bdone + 1; b <= o[t].bact; b++) fp[b] = (l - 1 == 0) ? 0 : ((l - 1 >= P[b]) ? 1 + Pon - b : 1);
            if (o[t].bact > bdone) bdone = o[t].bact;
            for (long b = 1; b <= o[t].bact; b++) { S += o[t].ls[b] + o[t].ms[b] * fp[b]; fp[b] += o[t].cnt[b]; }
            Pon += o[t].spr; }
    }
    for (long i = A + 1; i <= nP && P[i] <= SQX; i++) P2 -= (i - 1);
    for (int t = 0; t < KP; t++) { free(o[t].cnt); free(o[t].ls); free(o[t].ms); free(o[t].sv); free(o[t].pc); free(o[t].fw); }
    free(o); free(fp); free(PL); free(P); free(MU); free(LPF); free(PIY);
    return S + A - 1 - P2;
}
int main(int argc, char **argv) {
    u64 N = argc > 1 ? strtoull(argv[1], 0, 10) : 163; int th = argc > 2 ? atoi(argv[2]) : 16; omp_set_num_threads(th); TH = th; if (getenv("ALFA")) ALFA = atof(getenv("ALFA"));
    if (N == 0 && argc > 3) { u64 x = strtoull(argv[3], 0, 10); struct timespec q0, q1; clock_gettime(CLOCK_MONOTONIC, &q0); i64 r = pi_yaprak(x); clock_gettime(CLOCK_MONOTONIC, &q1);
        printf("π(%llu) = %lld   %.4f sn\n", (unsigned long long)x, (long long)r, (q1.tv_sec - q0.tv_sec) + (q1.tv_nsec - q0.tv_nsec) / 1e9); return 0; }
    if (N == 0) { fprintf(stderr, "kullanım: ./nasal_yaprak n [iş parçacığı]     π(x) için: ./nasal_yaprak 0 16 x\n"); return 1; }
    struct timespec a, b, c1; clock_gettime(CLOCK_MONOTONIC, &a);
    u64 g = rinv(N);
    i64 c = pi_yaprak(g), fark = (i64)N - c;
    clock_gettime(CLOCK_MONOTONIC, &c1);
    u64 W = (u64)((fark < 0 ? -fark : fark) * log((double)g) * 1.3) + 20000;
    u64 lo = fark > 0 ? g + 1 : (g > W + 2 ? g - W : 2), hi = fark > 0 ? g + W : g;   // küçük n'de g − W sıfırın altına düşmesin
    // önceki asallar √hi'ye kadar, onlar da parça parça ve çekirdeklere dağıtılarak (küçük dişlilerle)
    u64 kok = (u64)sqrt((double)hi) + 2, kk = (u64)sqrt((double)kok) + 2;
    char *ks = calloc(kk + 1, 1); uint32_t *Q = malloc(sizeof(uint32_t) * (kk + 10)); long nQ = 0;
    for (u64 q = 2; q <= kk; q++) if (!ks[q]) { Q[nQ++] = (uint32_t)q; for (u64 j = q * q; j <= kk; j += q) ks[j] = 1; }
    const u64 PB = 1 << 20; long nb = (long)(kok / PB + 1);
    uint32_t **bl = calloc(nb, sizeof(uint32_t *)); long *bn = calloc(nb, sizeof(long));
    #pragma omp parallel for schedule(dynamic)
    for (long t = 0; t < nb; t++) {
        u64 a0 = (u64)t * PB, a1 = a0 + PB - 1; if (a1 > kok) a1 = kok; if (a0 < 2) a0 = 2;
        char *s = malloc(PB); memset(s, 1, a1 - a0 + 1);
        for (long i = 0; i < nQ; i++) { u64 q = Q[i]; if (q * q > a1) break; u64 m = (a0 + q - 1) / q * q; if (m < q * q) m = q * q; for (; m <= a1; m += q) s[m - a0] = 0; }
        long c2 = 0; for (u64 v = a0; v <= a1; v++) c2 += s[v - a0];
        bl[t] = malloc(sizeof(uint32_t) * (c2 + 1)); long k2 = 0; for (u64 v = a0; v <= a1; v++) if (s[v - a0]) bl[t][k2++] = (uint32_t)v; bn[t] = k2; free(s);
    }
    long nP = 0; for (long t = 0; t < nb; t++) nP += bn[t];
    uint32_t *P = malloc(sizeof(uint32_t) * (nP + 1)); nP = 0; for (long t = 0; t < nb; t++) { memcpy(P + nP, bl[t], bn[t] * sizeof(uint32_t)); nP += bn[t]; free(bl[t]); }
    char *ac = NULL; (void)ac;
    int K = th; u64 boy = (hi - lo + 1 + K - 1) / K; i64 *say = calloc(K, sizeof(i64)); char **par = calloc(K, sizeof(char *));
    #pragma omp parallel for schedule(dynamic)
    for (int t = 0; t < K; t++) {                                   // her çekirdek kendi parçası, önceki asallarla
        u64 a0 = lo + t * boy, a1 = a0 + boy - 1; if (a1 > hi) a1 = hi; if (a0 > hi) continue;
        char *s = malloc(a1 - a0 + 1); memset(s, 1, a1 - a0 + 1);
        for (long i = 0; i < nP; i++) { u64 p = P[i]; u64 m = (a0 + p - 1) / p * p; if (m < p * p) m = p * p; for (; m <= a1; m += p) s[m - a0] = 0; }
        i64 cc = 0; for (u64 v = a0; v <= a1; v++) cc += s[v - a0]; say[t] = cc; par[t] = s;
    }
    u64 sonuc = 0;                                                   // birleştirme döngüsü
    if (fark > 0) { i64 k = c; for (int t = 0; t < K && !sonuc; t++) { if (k + say[t] < (i64)N) { k += say[t]; continue; }
        u64 a0 = lo + t * boy; for (u64 v = a0; ; v++) if (par[t][v - a0] && ++k == (i64)N) { sonuc = v; break; } } }
    else { i64 k = c; for (int t = K - 1; t >= 0 && !sonuc; t--) { if (k - say[t] >= (i64)N) { k -= say[t]; continue; }
        u64 a0 = lo + t * boy, a1 = a0 + boy - 1; if (a1 > hi) a1 = hi; for (u64 v = a1; ; v--) { if (par[t][v - a0]) { if (k == (i64)N) { sonuc = v; break; } k--; } if (v == a0) break; } } }
    clock_gettime(CLOCK_MONOTONIC, &b);
    printf("%llu. asal = %llu   süre %.4f sn   (sayım %.4f, boşluk %.4f, %d çekirdek)\n", (unsigned long long)N, (unsigned long long)sonuc,
           (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) / 1e9, (c1.tv_sec - a.tv_sec) + (c1.tv_nsec - a.tv_nsec) / 1e9,
           (b.tv_sec - c1.tv_sec) + (b.tv_nsec - c1.tv_nsec) / 1e9, th);
    return 0;
}
