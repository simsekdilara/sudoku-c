#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global degiskenler (Her yerden erismek kolay olsun diye)
int tahta[9][9];
int kopya_tahta[9][9]; // Cozumu saklamak icin
int sayac = 0; // Cozum sayisini tutacak

// Sayi oraya konulabilir mi diye bakar
int kontrol(int satir, int sutun, int sayi) {
    int i, j;

    // Ayni satirda var mi?
    for(i = 0; i < 9; i++) {
        if(tahta[satir][i] == sayi) return 0;
    }

    // Ayni sutunda var mi?
    for(i = 0; i < 9; i++) {
        if(tahta[i][sutun] == sayi) return 0;
    }

    // 3x3 kutuda var mi?
    int bas_satir = (satir / 3) * 3;
    int bas_sutun = (sutun / 3) * 3;

    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {
            if(tahta[bas_satir + i][bas_sutun + j] == sayi) return 0;
        }
    }

    return 1; // Sorun yoksa 1 doner
}

// Sudokuyu dolduran ana fonksiyon (Recursive)
int coz() {
    int r, c, sayi;
    int bos_yer_var = 0;

    // Bos yer (0) ariyoruz
    for(r = 0; r < 9; r++) {
        for(c = 0; c < 9; c++) {
            if(tahta[r][c] == 0) {
                bos_yer_var = 1;
                goto dongu_kir; // Buradan cikip islem yapalim
            }
        }
    }
    
    dongu_kir: // goto kullandim cunku ic ice donguden cikmak zor

    // Eger bos yer kalmadiysa bitmistir
    if(bos_yer_var == 0) return 1;

    // 1'den 9'a kadar dene
    for(sayi = 1; sayi <= 9; sayi++) {
        if(kontrol(r, c, sayi) == 1) {
            tahta[r][c] = sayi; // Sayiyi koy

            if(coz() == 1) return 1; // Devam et

            tahta[r][c] = 0; // Olmadiysa sil geri don (backtrack)
        }
    }

    return 0;
}

// Cozum sayisini bulan fonksiyon (Limit-2 kurali)
void cozum_sayisi_bul() {
    int r, c, sayi;
    int bos_var = 0;

    for(r = 0; r < 9; r++) {
        for(c = 0; c < 9; c++) {
            if(tahta[r][c] == 0) {
                bos_var = 1;
                goto arama_sonu;
            }
        }
    }
    
    arama_sonu:

    if(bos_var == 0) {
        sayac++; // Bir cozum bulduk
        return;
    }

    for(sayi = 1; sayi <= 9; sayi++) {
        // Eger 1'den fazla cozum bulduysak bosuna ugrasma (Hocanin istedigi kural)
        if(sayac > 1) return; 

        if(kontrol(r, c, sayi) == 1) {
            tahta[r][c] = sayi;
            cozum_sayisi_bul();
            tahta[r][c] = 0;
        }
    }
}

// Ekrana basma fonksiyonu
void yazdir(int gizli_mi) {
    int i, j;
    for(i = 0; i < 9; i++) {
        if(i % 3 == 0 && i != 0) printf("---------------------\n");
        
        for(j = 0; j < 9; j++) {
            if(j % 3 == 0 && j != 0) printf("| ");

            if(gizli_mi == 1 && tahta[i][j] == 0)
                printf("? ");
            else
                printf("%d ", tahta[i][j]);
        }
        printf("\n");
    }
}

 int main() {
    int i, j, k;
    srand(time(NULL)); // Her seferinde farkli olsun diye

    printf("Sudoku hazirlaniyor...\n");

    // Tabloyu sifirla
    for(i=0; i<9; i++)
        for(j=0; j<9; j++)
            tahta[i][j] = 0;

    // Rastgelelik olsun diye ilk satira birkac sayi atiyorum
    // Yoksa hep ayni sudokuyu uretiyor
    for(k=0; k<15; k++) {
        int r = rand() % 9;
        int c = rand() % 9;
        int num = (rand() % 9) + 1;
        if(kontrol(r, c, num)) {
            tahta[r][c] = num;
        }
    }

    // Kalanini bilgisayara cozdur
    if(coz() == 0) {
        // Bazen ilk koydugumuz rastgele sayilar yuzunden cozulemez, bastan baslatmak gerekir
        // Ama basit olsun diye hata verip kapatiyorum
        printf("Olusturulamadi, tekrar calistirin.\n");
        return 0;
    }

    // Cozumu hafizaya alalim
    for(i=0; i<9; i++)
        for(j=0; j<9; j++)
            kopya_tahta[i][j] = tahta[i][j];

    // Simdi sayilari silip bulmaca yapalim
    int silinecek = 40; // Kac tane bosluk olsun
    int deneme = 0;

    while(silinecek > 0 && deneme < 1000) {
        int r = rand() % 9;
        int c = rand() % 9;

        if(tahta[r][c] != 0) {
            int yedek = tahta[r][c];
            tahta[r][c] = 0; // Sildim
        // Hemen kontrol et: Tek cozumu mu var?
            sayac = 0;
            cozum_sayisi_bul();

            if(sayac != 1) {
                // Eger cozum sayisi 1 degilse (2 veya daha fazlaysa)
                // O sayiyi silmek hatali olur, geri koy.
                tahta[r][c] = yedek;
            } else {
                // Sorun yok, silinmis kalsin
                silinecek--;
            }
        }
        deneme++;
    }

    printf("\n>>> Soru <<<\n");
    yazdir(1); // 1 modu soruyu basar (? isaretli)

    printf("\n>>> Cevap <<<\n");
    // Cevabi basmak icin orjinal tabloyu geri yukluyoruz
    for(i=0; i<9; i++)
        for(j=0; j<9; j++)
            tahta[i][j] = kopya_tahta[i][j];
            
    yazdir(0); // 0 modu sayilari basar

    return 0;
}