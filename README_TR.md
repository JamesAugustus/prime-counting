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

Aynı makine (Ryzen 7 9700X, 16 iş parçacığı), aynı soru, her programın kendi saatiyle saniye, tek koşu, 1 Aralık 2026'da ölçüldü. Hakemler primesieve 12.12 ve primecount 8.1. Bütün cevaplar her tarafta aynı.

| n | n'inci asal | takvimli dişli, 1 çekirdek | sayımın sayımı, 1 çekirdek | primesieve, 1 çekirdek | primesieve, 16 | primecount, 1 çekirdek |
|---|---|---|---|---|---|---|
| 10⁷ | 179 424 673 | 0,656 | 0,001 |  |  |  |
| 10⁸ | 2 038 074 743 | 7,71 | 0,007 | 0,105 | 0,016 | < 0,001 |
| 10⁹ | 22 801 763 489 |  | 0,038 | 1,313 | 0,233 | 0,001 |
| 10¹⁰ | 252 097 800 623 |  | 0,208 | 17,97 | 3,02 | 0,004 |
| 10¹¹ | 2 760 727 302 517 |  | 1,177 | 262,0 | 41,25 | 0,016 |

10¹¹'de sayım tek çekirdekle, tek çekirdekli primesieve'den yaklaşık 220 kat, 16 iş parçacıklı primesieve'den 35 kat hızlı cevap verir. Tek çekirdekli primecount ise sayımdan 74 kat hızlı cevap verir.

Hızlandıran adım. İlk sürüm zamanının neredeyse hepsini son boşluğu taramakta harcıyordu. Boşluğu önceki asallarla temizlemek 10⁹. asalı 3,39 sn'den 0,039 sn'ye indirdi.

Daha büyük n, Meissel katıyla ve kendi motorumla (yapraklar, 30 030 evren deseni, 64'lük gruplar üstünde sayaç ağacı).

| n | n'inci asal | Meissel katı, 1 çekirdek | yaprak motoru, 16 | primecount, 1 çekirdek | primecount, 16 |
|---|---|---|---|---|---|
| 10¹¹ | 2 760 727 302 517 | 0,206 |  | 0,016 | 0,006 |
| 10¹² | 29 996 224 275 833 | 2,160 | 0,137 | 0,064 | 0,030 |
| 10¹³ | 323 780 508 946 331 | 17,3 | 0,398 | 0,266 | 0,049 |
| 10¹⁴ | 3 475 385 758 524 527 |  | 1,972 | 1,075 | 0,156 |
| 10¹⁶ | 394 906 913 903 735 329 |  | 77,5 | 18,7 | 2,50 |

10¹⁶ satırı 30 Kasım 2026'da, programın tamamının süresi olarak ölçüldü. Yaprak motoru koşudan koşuya yaklaşık yüzde 20 oynar.

## Bu nedir, ne değildir

1. Primesieve ile yarış tek bir soruda, n'inci asal hangi sayıdır. Primesieve yoldaki her asalı üretir, sayım üretmez. Asalları listelemek için primesieve yerinde durur.
2. Yöntem bilinir, tam olarak bu biçimiyle. Tablo ve güncelleme satırı, Lucy_Hedgehog'un Project Euler forumunda yazdığı yöntemdir, orada `S[v] -= S[v//p] - S[p-1]`, `S`'nin anlamı da aynı. Arkasında Legendre'ın özyinelemesi (1808) ve Meissel'in çalışması (1870) durur. Ben buna, dişli sayımı Pascal üçgeninin içine konursa ne olur diye sorarak vardım. Benim olan o yol, dişli ve kapı dili ve programlardır. Formül benim değildir.
3. Primecount her büyüklükte çok öndedir. Tek çekirdekte 10¹¹. asalı sayımdan 74 kat hızlı verir (0,016 sn'ye 1,177 sn). Yaprak motorum 16 iş parçacığıyla tek iş parçacıklı primecount'a yetişemez (10¹³'te 0,398 sn'ye 0,266 sn), 16 iş parçacıklı primecount'un ise 10¹³'te 8 kat, 10¹⁶'da 31 kat gerisindedir. Fark n ile büyür. Primecount, Deléglise ile Rivat'ın ve Gourdon'un yöntemlerini kullanır.
4. Yaprak motoru kütüphane kullanmaz. Primecount yalnız hakemdi.

## Programlar

Tablo ve derleme satırları [`README.md`](README.md) içinde. Her program n alır, n'inci asalı ve süresini yazar. Program açıklamaları ve çıktıları Türkçedir. Ham süre satırları [`results/`](results/) içinde.

## Lisans

Programlar MIT lisansı altındadır (`LICENSE`). Metin Creative Commons Atıf 4.0 Uluslararası lisansı altındadır (`LICENSE-CC-BY-4.0`). Telif (c) 2026 James Augustus.

## Durum

Cevaplar tablolardaki her n için ve n = 1 … 3000 için primesieve ve primecount ile karşılaştırıldı. Dişlilerin arkasındaki teoremler ve formüller [prime-theorems](https://github.com/JamesAugustus/prime-theorems) içinde, tez [prime-numbers](https://github.com/JamesAugustus/prime-numbers) içinde.
