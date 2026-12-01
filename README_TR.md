# Dişlilerle asal saymak

James Augustus · ORCID [0009-0002-7286-7730](https://orcid.org/0009-0002-7286-7730) · Aralık 2026 · sürüm 1.0

n'inci asal hangi sayıdır, yoldaki her sayıyı elemeden. Sayımlar sayılır, Pascal kuralının biçimiyle, son boşluğu da önceki asallar tek seferde temizler. Beş küçük C programı, her biri tek dosya, ölçümleriyle.

English [`README.md`](README.md)

## Fikir

```
S[v] ← S[v] − ( S[v/p] − S[p − 1] )        her dişli p bir kez dokunur, v ≥ p² için
S[x] = π(x)
```

`S[v]`, `v`'ye kadar kaç sayının kapısının hâlâ açık olduğudur. `v` yalnız `x/i` değerlerini gezer, yaklaşık `2√x` tane. Her dişli `p` tabloya bir kez dokunur, önceki iki gözün farkıyla, Pascal kuralının biçimiyle. Sonunda `S[x]`, `x`'e kadarki asal sayısıdır. Asal listesi tutulmaz.

n'inci asal için önce bir tahmin `g`, sonra bu sayımla `π(g)`, sonra kalan küçük boşluk. O boşluğu köküne kadarki dişliler tek seferde temizler, çünkü önceki asallar sonrakilere yardım eder.

## Ölçümler

Aynı makine (Ryzen 7 9700X, 16 iş parçacığı), aynı soru, programın tamamının süresi, saniye, 1 Aralık 2026'da ölçüldü. Hakemler primesieve 12.12 ve primecount 8.1. Bütün cevaplar her tarafta aynı.

| n | n'inci asal | takvimli dişli, 1 çekirdek | sayımın sayımı, 1 çekirdek | primesieve, 1 çekirdek | primesieve, 16 | primecount, 1 çekirdek |
|---|---|---|---|---|---|---|
| 10⁷ | 179 424 673 | 0,657 | 0,002 | | | |
| 10⁸ | 2 038 074 743 | 7,71 | 0,008 | 0,107 | 0,019 | 0,002 |
| 10⁹ | 22 801 763 489 | | 0,039 | 1,330 | 0,237 | 0,003 |
| 10¹⁰ | 252 097 800 623 | | 0,209 | 17,97 | 3,02 | 0,005 |
| 10¹¹ | 2 760 727 302 517 | | 1,179 | 262,0 | 41,25 | 0,018 |

10¹¹'de sayım tek çekirdekle, tek çekirdekli primesieve'den 222 kat, 16 iş parçacıklı primesieve'den 35 kat hızlı cevap verir.

Hızlandıran adım. İlk sürüm zamanının neredeyse hepsini son boşluğu taramakta harcıyordu. Boşluğu önceki asallarla temizlemek 10⁹. asalı 3,39 sn'den 0,039 sn'ye indirdi.

Daha büyük n, Meissel katıyla ve kendi motorumla (yapraklar, 30 030 evren deseni, 64'lük gruplar üstünde sayaç ağacı).

| n | n'inci asal | Meissel katı, 1 çekirdek | yaprak motoru, 16 | primecount, 1 çekirdek | primecount, 16 |
|---|---|---|---|---|---|
| 10¹¹ | 2 760 727 302 517 | 0,222 | | 0,018 | 0,007 |
| 10¹² | 29 996 224 275 833 | 2,176 | 0,102 | 0,069 | 0,027 |
| 10¹³ | 323 780 508 946 331 | 17,36 | 0,440 | 0,268 | 0,063 |
| 10¹⁴ | 3 475 385 758 524 527 | | 2,10 | 1,087 | 0,169 |
| 10¹⁶ | 394 906 913 903 735 329 | | 77,5 | 18,7 | 2,50 |

10¹⁶ satırı 30 Kasım 2026'da ölçüldü.

## Bu nedir, ne değildir

1. Primesieve ile yarış tek bir soruda, n'inci asal hangi sayıdır. Primesieve yoldaki her asalı üretir, sayım üretmez. Asalları listelemek için primesieve yerinde durur.
2. Yöntem bilinen bir çizgidir. Legendre 1808, Meissel 1870, tablo biçimi Lucy'ninki olarak bilinir (2012). Ben buna, dişli sayımı Pascal üçgeninin içine konursa ne olur diye sorarak vardım. Benim olan o yol, dişli ve kapı dili ve programlardır.
3. Primecount her büyüklükte öndedir, 16 iş parçacığında 10¹³'te yaklaşık 7 kat, 10¹⁶'da 31 kat, ve fark n ile büyür. Deléglise ile Rivat'ın ve Gourdon'un yöntemlerini kullanır.
4. Yaprak motoru kütüphane kullanmaz. Primecount yalnız hakemdi.

## Programlar

Tablo ve derleme satırları [`README.md`](README.md) içinde. Her program n alır, n'inci asalı ve süresini yazar. Program açıklamaları ve çıktıları Türkçedir. Ham süre satırları [`results/`](results/) içinde.

## Lisans

Programlar MIT lisansı altındadır (`LICENSE`). Metin Creative Commons Atıf 4.0 Uluslararası lisansı altındadır (`LICENSE-CC-BY-4.0`). Telif (c) 2026 James Augustus.

## Durum

Cevaplar tablolardaki her n için ve n = 1 … 3000 için primesieve ve primecount ile karşılaştırıldı. Dişlilerin arkasındaki teoremler ve formüller [prime-theorems](https://github.com/JamesAugustus/prime-theorems) içinde, tez [prime-numbers](https://github.com/JamesAugustus/prime-numbers) içinde.
