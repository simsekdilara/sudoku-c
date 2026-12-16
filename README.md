# Sudoku üretici (C)

Her çalıştırmada **tek çözümü olan** yeni bir 9x9 sudoku üretir, önce soruyu sonra cevabı yazdırır.
Birinci sınıf programlama dersinin ek ödevi olarak yazdım.

```
? 2 3 | ? 5 6 | 8 7 ?
4 5 9 | ? 8 ? | ? ? 6
6 7 8 | ? 3 ? | 1 4 ?
---------------------
? 8 1 | ? 7 4 | ? ? 3
? 4 ? | 6 ? ? | ? ? 2
9 ? 7 | 3 ? 1 | 4 ? ?
---------------------
5 ? 2 | ? 6 3 | ? ? 4
8 3 ? | 9 ? ? | ? ? ?
? ? 6 | ? ? ? | ? 2 1
```

## Çalıştırma

```
gcc -std=c99 -Wall -Wextra -O2 sudoku.c -o sudoku
./sudoku
```

## Nasıl çalışıyor?

1. Boş tahtaya kurallara uyan birkaç rastgele sayı konur.
2. `coz()` tahtanın kalanını **backtracking** ile doldurur: boş hücreye bir sayı dener,
   ileride tıkanırsa sayıyı silip bir sonrakini dener.
3. Rastgele hücreler silinir. Her silmeden sonra `cozum_sayisi_bul()` çözümleri sayar ve
   ikinci çözümü bulduğu anda durur.
4. Çözüm sayısı 1 değilse silinen sayı geri konur. Bulmaca bu yüzden hep tek çözümlüdür.

## Bilinen eksikler

- Baştaki rastgele sayılar bazen çözümü zorlaştırıyor: 60 denemenin 1'i 3 saniyeyi aştı.
- Baştaki sayılar çözülemeyen bir tahta oluşturursa program kendisi yeniden denemiyor, tekrar çalıştırmak gerekiyor.
- Tahta global değişkende tutuluyor; fonksiyonlara parametre olarak verilmesi daha temiz olur.
