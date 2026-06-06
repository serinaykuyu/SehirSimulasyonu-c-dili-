#include "Oyun.h"
#include "DosyaIslemleri.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void oyunSehirleriOlustur(Oyun this, char* girdiler) {
    char* token = strtok(girdiler, " \n");
    
    while (token != NULL) {
        int sayi = atoi(token);
        int ilceSayisi = (sayi / 10) % 10;  //onlar basamağı
        int mahalleSayisi = sayi % 10;   //birler basamağı

        int yeniMahalle = mahalleSayisi;
        if (yeniMahalle == 0) yeniMahalle = 1;  //mahalle yoksa 1 tane varmış gibi yap

        if (ilceSayisi > 0) {
            while (yeniMahalle % ilceSayisi != 0) {
                yeniMahalle++;   ////bölünene kadar birler basamağını arttırma işlemi
                if (yeniMahalle > 9) yeniMahalle = 1;    ////9'dan sonra 1 ile devam
            }
        }

        int toplamMahalleSayisi = yeniMahalle;
        int ilceBasinaDusenMahalle;

        if (ilceSayisi == 0) {  //ilçe yoksa 1 tane ilçe varmış gibi davranarak mahalleleri o ilçeye atarız
                ilceBasinaDusenMahalle = toplamMahalleSayisi;
            } else {
                ilceBasinaDusenMahalle = toplamMahalleSayisi / ilceSayisi;
            }

        int yeniNufus = sayi - mahalleSayisi + yeniMahalle;   //mahalle ve ilçe bölümünü yaparken sadece birler basamağı değişecek şekilde bölünecek
            														//hale getirdikten sonra yeni oluşan nüfusun hesaplanması

        while (yeniNufus % toplamMahalleSayisi != 0) { //nüfus tam bölünene kadar arttırılır ve burda ilçe/mahalle gibi sadece birler basamağı değil,
            												//direkt arttırılır
                yeniNufus++;
            }

        int mahalleNufusu = yeniNufus / toplamMahalleSayisi;
        Sehir sehir = SehirOlustur(rastgeleSehirGetir(), yeniNufus);

        int donguIlceSayisi = (ilceSayisi == 0) ? 1 : ilceSayisi;

        for (int i = 0; i < donguIlceSayisi; i++) {
            Ilce ilce = IlceOlustur(rastgeleIlceGetir(), ilceBasinaDusenMahalle * mahalleNufusu);

            for (int j = 0; j < ilceBasinaDusenMahalle; j++) {
                Mahalle mahalle = MahalleOlustur(rastgeleMahalleGetir(), mahalleNufusu);

                for (int k = 0; k < mahalleNufusu; k++) {
                    int yas = rand() % 51;
                    Kisi kisi = KisiOlustur(rastgeleKisiGetir(), yas);
                    mahalle->kisiEkle(mahalle, kisi);
                }
                ilce->mahalleEkle(ilce, mahalle);
            }
            sehir->ilceEkle(sehir, ilce);
        }
        
        this->sehirSayisi++;
        this->sehirler = (Sehir*)realloc(this->sehirler, this->sehirSayisi * sizeof(Sehir));
        this->sehirler[this->sehirSayisi - 1] = sehir;

        token = strtok(NULL, " \n");
    }
}

void oyunYokEt(Oyun this) {   //garbage collector olmadığından nesneleri biz yok ederiz
    if (this == NULL) return;
    for (int i = 0; i < this->sehirSayisi; i++) {
        this->sehirler[i]->yokEt(this->sehirler[i]);
    }
    if (this->sehirler != NULL) free(this->sehirler);
    free(this);
}

Oyun OyunOlustur() {
    Oyun this = (Oyun)malloc(sizeof(struct OYUN));
    this->sehirler = NULL;
    this->sehirSayisi = 0;
    this->sehirleriOlustur = oyunSehirleriOlustur;
    this->yokEt = oyunYokEt;
    return this;
}