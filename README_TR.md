# Dişlilerle asal saymak

James Augustus · ORCID [0009-0002-7286-7730](https://orcid.org/0009-0002-7286-7730) · Aralık 2026 · sürüm 1.0

n'inci asal hangi sayıdır. Burada üç ayrı şey var ve aşağıda birbirinden ayrı tutulur. Küçük programlar, her biri tek dosya, ölçümleriyle.

English [`README.md`](README.md)

[![Sayaçlarla n'inci asal](https://raw.githubusercontent.com/JamesAugustus/prime-numbers/main/figures/cards/TR/10_sayaclarla_n_asal.png)](#benim-yöntemim)

## Burada üç şey var

| | nedir | bugünkü benzerleri | hızı |
|---|---|---|---|
| [Benim yöntemim](#benim-yöntemim) | her asal bir dişli, yalnız toplayan ve geri alan bir sayaç, sayımlar ikinci bir üçgende toplanır | parçalı elek, primesieve'deki gibi, ve tepeden okunan toplam ağacı. Düzenin bütünü okuduğum kaynaklarda bulunmadı, bilinen olabilir | 10⁸. asal ekran kartında 0,086 sn, 16 iş parçacığında 0,056 sn. Primesieve tek iş parçacığında 0,105 sn, 16'da 0,016 sn |
| [En hızlı motorum](#en-hızlı-motorum-yaprak-motoru) | yaprak motoru, asalları gezmek yerine sayar | Meissel'in, Lehmer'in, Lagarias, Miller ile Odlyzko'nun ve Deléglise ile Rivat'ın yöntemi. Bugünkü program primecount. Buradaki program kütüphanesiz yazıldı | 10⁹. asal 0,004 sn, 16 iş parçacıklı primesieve'de 0,224 sn. Primecount önde |
| [Bilinen kestirme](#bilinen-kestirme-kıyas-için) | sayımın sayımı, tek güncelleme satırı | Lucy_Hedgehog'un Project Euler forumundaki yöntemi, aynı güncelleme satırı. Arkasında Legendre'ın özyinelemesi durur | 10¹¹'de tek çekirdekli primesieve'den yaklaşık 220 kat hızlı |

## Buraya nasıl geldim

Bunların hepsine elimle geldim, dişlilerden ve Pascal üçgeninden. Yolda başkalarının çoktan bulduğu yöntemlere vardım, bir yöntem de kendim buldum. Onlarınkini elimle yeniden keşfedip üstünde yeni şeyler deniyorum. Çocukluğumdan beri aklımdan çıkmayan soruları bu insanlar benden çok önce çözmüş, hepsine saygım büyük. Bu depo o yolu gösterir, her adımda fikrin kimin olduğunu da söyler.

## Benim yöntemim

Her asal bir dişlidir, her dişli de yalnız toplayan ve geri alan bir sayaçtır. Sayaçlar ya ekran kartında ya işlemcide çalışır, sayımlar ikinci bir üçgende buluşur. Sonuçlar aşağıda ayrı ayrı verilmiştir.

```
1. koordinat    her çekirdeğe, bir kez, her G dişlisinin ilk penceresinde ilk nereye düştüğü söylenir
                G bir dişli, köke kadar bir asal.  L pencerenin uzunluğu.  k dişlinin bir sonraki düşeceği yer
2. kaydırma     k ← k + G        pencere içinde, her düşüş bir kapıyı kapatır
                k ← k − L        pencerenin sonunda, kalan bir sonraki pencerenin başıdır
3. sayım        pencerenin açık kapıları sayılır
4. üçgen        T[s][i] = T[s−1][2i] + T[s−1][2i+1]      her göz altındaki iki gözün toplamıdır
5. iniş         n ≤ T[sol]  ise sola,   değilse  n ← n − T[sol]  ve sağa        T[sol] sol çocuktur, T[s−1][2i]
```

Pencere içinde bölme de çarpma da yoktur. n'inci asal üçgenden aşağı inilerek okunur, yalnız son pencere sayı sayı taranır.

1 Aralık 2026'da ölçüldü, saniye, sayımın kendisi her programın kendi saatiyle. Makine Ryzen 7 9700X (8 çekirdek, 16 iş parçacığı) ve Radeon RX 9060 XT 16 GB. Hakem primesieve 12.12.

| n | n'inci asal | yöntemim, ekran kartı | yöntemim, işlemci, 16 iş parçacığı | yöntemim, işlemci, 1 iş parçacığı | primesieve, 1 iş parçacığı | primesieve, 16 iş parçacığı |
|---|---|---|---|---|---|---|
| 10⁷ | 179 424 673 | 0,0076 | 0,016 | 0,067 | 0,006 | 0,002 |
| 10⁸ | 2 038 074 743 | 0,086 | 0,115 | 0,872 | 0,105 | 0,016 |
| 10⁹ | 22 801 763 489 |  | 1,49 | 12,20 | 1,318 | 0,224 |

Kazanç hızda değil, yöntemdedir. Aynı sayaçlar hem ekran kartında hem işlemcide çalışır, pencere içinde bölme de çarpma da yoktur. Hızda ekran kartı tek iş parçacıklı primesieve ile başa baştır, 16 iş parçacıklı primesieve'in yaklaşık 5 kat gerisindedir. İşlemcide yöntemim, aynı iş parçacığı sayısında primesieve'in yaklaşık 8 kat gerisindedir. Ekran kartı sürümü 4·10⁹'a kadarki asallara ulaşır. Ekran kartını başlatmak saniyenin üçte biri kadar sürer, bu yüzden tek bir soru için işlemci sürümü önce bitirir (10⁸'de programın tamamı 0,128 sn'ye 0,424 sn).

Dişliler köke kadarki asallardır ve önce bulunur. Üçgen küçüktür. Yaprakları sayılar değil pencerelerdir, 10⁸'de 16 277 tane, bütün katlarıyla yaklaşık 250 KB. Her çekirdek 8 KB'lık tek bir pencere tutar.

### Aynı sayaçlar, 30 030 evren deseniyle

Kendi çalışmamdan iki parça daha aynı yöntemi yaklaşık 2 ile 2,7 kat hızlandırır. En küçük beş dişlinin, 3, 5, 7, 11 ve 13'ün kapattığı kapılar bir kez desen olarak çizilir ve her pencereye kopyalanır, o dişliler bir daha dönmez. Pencere 32 KB'dır, son pencere de sayı sayı değil aynı sayaçlarla okunur.

| n | desenle, 16 iş parçacığı | desenle, 1 iş parçacığı | primesieve, 1 iş parçacığı | primesieve, 16 iş parçacığı |
|---|---|---|---|---|
| 10⁷ | 0,008 | 0,027 | 0,006 | 0,002 |
| 10⁸ | 0,056 | 0,336 | 0,105 | 0,016 |
| 10⁹ | 0,66 | 4,56 | 1,318 | 0,224 |

Aynı iş parçacığı sayısında primesieve hâlâ yaklaşık 3 kat öndedir, önce 8 kattı. Küçük asalların desenini pencereye kopyalamak bilinen ön elemedir.

İçinde bilinen ne var. Pencere pencere elemek parçalı elektir, tepeden inilerek okunan toplam ağacı da bilinen bir yapıdır. Buradaki düzen, yani koordinatın bir kez verilmesi, yalnız toplayan ve geri alan sayaçlar ve sayımların ekran kartında bir üçgende toplanması, okuduğum kaynaklarda bulunmadı. Bilinen olabilir.

## En hızlı motorum, yaprak motoru

Tek bir n'inci asal için buradaki en hızlı program budur. Yoldaki asalları gezmez, sayar.

```
π(x) = φ(x, a) + a − 1 − P2          a = π(y),  y = α·∛x
```

`φ(x, a)`, `x`'e kadar ilk `a` dişliden hiçbirinin düşmediği sayıların adedidir ve yapraklardan okunur. Zor yapraklar, dişliler sayı doğrusunun parçaları üstünde dönerken açık kapı sayacından okunur. Her parça 30 030 evren deseniyle hazır başlar, sayaç 64'lük gruplar üstünde bir ağaçtır. Kolay yapraklar yalnız asal sayısından okunur. Parçalar iş parçacıklarına dağıtılır. Sayımla bu motorun arasında Meissel katı durur.

| n | n'inci asal | Meissel katı, 1 çekirdek | yaprak motoru, 16 | primecount, 1 çekirdek | primecount, 16 |
|---|---|---|---|---|---|
| 10⁹ | 22 801 763 489 | 0,009 | 0,004 | 0,001 | 0,001 |
| 10¹⁰ | 252 097 800 623 |  | 0,009 | 0,004 | 0,002 |
| 10¹¹ | 2 760 727 302 517 | 0,206 | 0,045 | 0,016 | 0,006 |
| 10¹² | 29 996 224 275 833 | 2,160 | 0,089 | 0,064 | 0,013 |
| 10¹³ | 323 780 508 946 331 | 17,3 | 0,398 | 0,266 | 0,049 |
| 10¹⁴ | 3 475 385 758 524 527 |  | 1,972 | 1,075 | 0,156 |
| 10¹⁶ | 394 906 913 903 735 329 |  | 77,5 | 18,7 | 2,50 |

10⁹. asal burada 0,004 sn sürer, 16 iş parçacıklı primesieve'de 0,224 sn. Primecount her büyüklükte öndedir, aşağıda 3. maddeye bak. 10¹⁶ satırı 30 Kasım 2026'da, programın tamamının süresi olarak ölçüldü. Yaprak motoru koşudan koşuya yaklaşık yüzde 20 oynar.

İçinde bilinen ne var. Yapraklı formül Meissel'in, Lehmer'in ve Lagarias, Miller ile Odlyzko'nun bilinen yöntemidir, kolay ve zor yaprak ayrımı da Deléglise ile Rivat'ın çizgisindedir. Benim olan programdır, dişlilerden yola çıkılarak ve kütüphanesiz yazıldı.

## Bilinen kestirme, kıyas için

Elemeden saymak. Bu formül benim değildir, aşağıda 2. maddeye bak.

```
S[v] ← S[v] − ( S[v/p] − S[p − 1] )        her dişli p bir kez dokunur, v ≥ p² için
S[x] = π(x)
```

`S[v]`, `v`'ye kadar kaç sayının kapısının hâlâ açık olduğudur. n'inci asal için önce bir tahmin `g`, sonra bu sayımla `π(g)`, sonra kalan küçük boşluk, köküne kadarki dişlilerle tek seferde temizlenir.

| n | n'inci asal | takvimli dişli, 1 çekirdek | sayımın sayımı, 1 çekirdek | primesieve, 1 çekirdek | primesieve, 16 | primecount, 1 çekirdek |
|---|---|---|---|---|---|---|
| 10⁷ | 179 424 673 | 0,656 | 0,001 |  |  |  |
| 10⁸ | 2 038 074 743 | 7,71 | 0,007 | 0,105 | 0,016 | < 0,001 |
| 10⁹ | 22 801 763 489 |  | 0,038 | 1,313 | 0,233 | 0,001 |
| 10¹⁰ | 252 097 800 623 |  | 0,208 | 17,97 | 3,02 | 0,004 |
| 10¹¹ | 2 760 727 302 517 |  | 1,177 | 262,0 | 41,25 | 0,016 |

10¹¹'de sayım tek çekirdekle, tek çekirdekli primesieve'den yaklaşık 220 kat, 16 iş parçacıklı primesieve'den 35 kat hızlı cevap verir. Tek çekirdekli primecount ise sayımdan 74 kat hızlı cevap verir. Son boşluğu önceki asallarla temizlemek 10⁹. asalı 3,39 sn'den 0,039 sn'ye indirdi.

## Bu nedir, ne değildir

1. Primesieve ile yarış tek bir soruda, n'inci asal hangi sayıdır. Primesieve yoldaki her asalı üretir, sayım üretmez. Asalları listelemek için primesieve yerinde durur.
2. Kestirme bilinir, tam olarak bu biçimiyle. Tablo ve güncelleme satırı, Lucy_Hedgehog'un Project Euler forumunda yazdığı yöntemdir, orada `S[v] -= S[v//p] - S[p-1]`, `S`'nin anlamı da aynı. Arkasında Legendre'ın özyinelemesi (1808) ve Meissel'in çalışması (1870) durur. Ben buna, dişli sayımı Pascal üçgeninin içine konursa ne olur diye sorarak vardım. Benim olan o yol, dişli ve kapı dili ve programlardır. Formül benim değildir.
3. Primecount her büyüklükte çok öndedir. Tek çekirdekte 10¹¹. asalı sayımdan 74 kat hızlı verir (0,016 sn'ye 1,177 sn). Yaprak motorum 16 iş parçacığıyla tek iş parçacıklı primecount'a yetişemez (10¹³'te 0,398 sn'ye 0,266 sn), 16 iş parçacıklı primecount'un ise 10¹³'te 8 kat, 10¹⁶'da 31 kat gerisindedir. Fark n ile büyür. Primecount, Deléglise ile Rivat'ın ve Gourdon'un yöntemlerini kullanır.
4. Yaprak motoru kütüphane kullanmaz. Primecount yalnız hakemdi.

## Programlar

Tablo ve derleme satırları [`README.md`](README.md) içinde. Her program n alır, n'inci asalı ve süresini yazar. Program açıklamaları ve çıktıları Türkçedir. Ham süre satırları [`results/`](results/) içinde.

## Resimler

Bu çalışmanın iki kartı, kendi yöntemim ve bilinen kestirme, öbür formül kartlarıyla birlikte [prime-numbers/figures/cards](https://github.com/JamesAugustus/prime-numbers/tree/main/figures/cards) içinde durur, İngilizce ve Türkçe.

## Lisans

Programlar MIT lisansı altındadır (`LICENSE`). Metin Creative Commons Atıf 4.0 Uluslararası lisansı altındadır (`LICENSE-CC-BY-4.0`). Telif (c) 2026 James Augustus.

## Durum

Her programın cevabı, bu deponun taze bir kopyasından derlenerek primecount ile karşılaştırıldı. Yaklaşık 115 bin deneme, küçük n'ler tek tek, rastgele büyük n'ler ve pencere sınırları. Satırları [`results/`](results/) içinde. Dişlilerin arkasındaki teoremler ve formüller [prime-theorems](https://github.com/JamesAugustus/prime-theorems) içinde, tez [prime-numbers](https://github.com/JamesAugustus/prime-numbers) içinde.
