#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Menu.h"
#include "Oyun.h"
#include "Hesaplamalar.h"
#include "DosyaIslemleri.h"

int main() {
    srand(time(NULL)); 
    
    verileriYukle("veriler.txt");  //isimleri almak için faker ile ürettiğim dosyayı okuyorum

    Menu menu = MenuOlustur();
    int turSayisi = menu->turSayisiniAl(menu);
    
    char girdiler[512];
    menu->baslangicDegerleriniAl(menu, girdiler, sizeof(girdiler));

    Oyun oyun = OyunOlustur();
    oyun->sehirleriOlustur(oyun, girdiler);

    Hesaplamalar hesapla = HesaplamalarOlustur(&(oyun->sehirler), &(oyun->sehirSayisi));

    menu->durumYazdir(menu, "BASLANGIC DURUMU", oyun->sehirler, oyun->sehirSayisi);
    menu->ekraniTemizle(menu);

    for (int i = 0; i < turSayisi; i++) {
        hesapla->turAtla(hesapla);
        char baslik[50];
        sprintf(baslik, "TUR %d", (i + 1));
        menu->durumYazdir(menu, baslik, oyun->sehirler, oyun->sehirSayisi);
        menu->ekraniTemizle(menu);
    }

    menu->durumYazdir(menu, "SON DURUM", oyun->sehirler, oyun->sehirSayisi);
    menu->sonEkran(menu, oyun->sehirler, oyun->sehirSayisi);

    hesapla->yokEt(hesapla);
    menu->yokEt(menu);
    oyun->yokEt(oyun); 

    return 0;
}