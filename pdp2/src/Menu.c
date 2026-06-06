#include "Menu.h"
#include <stdio.h>
#include <stdlib.h>

int menuTurSayisiniAl(Menu this) {
    int turSayisi;
    printf("Oyunun calisacagi tur sayisini giriniz: ");
    scanf("%d", &turSayisi);
    while(getchar() != '\n'); //buffer temizleme (Java'daki scanner.nextLine() karşılığıymış)
    return turSayisi;
}

void menuBaslangicDegerleriniAl(Menu this, char* buffer, int boyut) {
    printf("Sehirlerin baslangic degerlerini aralarinda bosluk birakarak giriniz:\n");
    fgets(buffer, boyut, stdin);
}

void menuDurumYazdir(Menu this, const char* baslik, Sehir* sehirler, int sehirSayisi) {
    printf("~~ %s ~~\n", baslik);
    for (int i = 0; i < sehirSayisi; i++) {
        printf("[%d]", sehirler[i]->super->getNufus(sehirler[i]->super));
        if ((i + 1) % 5 != 0 && i != sehirSayisi - 1) {
            printf("-");
        }
        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }
    printf("\n\n");
}

void menuEkraniTemizle(Menu this) {
    system("cls");  //windows için yazdığımızdan direkt bunu kullanınca oluyor
}

void menuSonEkran(Menu this, Sehir* sehirler, int sehirSayisi) {
    Sehir secilenSehir = NULL;
    int satir, sutun;

    while (1) {
        printf("Incelemek istediginiz sehrin satir indeksini girin (0'dan baslar): ");
        scanf("%d", &satir);
        printf("Incelemek istediginiz sehrin sutun indeksini girin (0'dan baslar): ");
        scanf("%d", &sutun);

        int arananIndeks = (satir * 5) + sutun;

        if (arananIndeks >= 0 && arananIndeks < sehirSayisi) {
            secilenSehir = sehirler[arananIndeks];
            break;
        } else {
            printf("Girdiginiz satir veya sutunda bir sehir yok, lutfen tekrar deneyin.\n\n");
        }
    }

    int sehirToplamMahalle = 0;
    for (int i = 0; i < secilenSehir->ilceSayisi; i++) {
        sehirToplamMahalle += secilenSehir->ilceler[i]->mahalleSayisi;
    }
    
    int toplamIlce = secilenSehir->ilceSayisi;

    printf("\nSehir: %s  Nufus: %d\n", secilenSehir->super->getAd(secilenSehir->super), secilenSehir->super->getNufus(secilenSehir->super));
    printf("Toplam Ilce: %d  Toplam Mahalle: %d\n\n", toplamIlce, sehirToplamMahalle);

    int ilceSayaci = 0;
    for (int i = 0; i < toplamIlce; i++) {
        ilceSayaci++;
        Ilce ilce = secilenSehir->ilceler[i];
        printf("  Ilce: %s  Nufus: %d\n", ilce->super->getAd(ilce->super), ilce->super->getNufus(ilce->super));

        int mahalleSayaci = 0;
        int toplamMahalle = ilce->mahalleSayisi;

        for (int j = 0; j < toplamMahalle; j++) {
            mahalleSayaci++;
            Mahalle mahalle = ilce->mahalleler[j];
            printf("    Mahalle: %s  Nufus: %d\n", mahalle->super->getAd(mahalle->super), mahalle->super->getNufus(mahalle->super));
            printf("      Kisiler:\n");

            for (int k = 0; k < mahalle->kisiSayisi; k++) {
                Kisi kisi = mahalle->kisiler[k];
                printf("        %d - %s - Yas: %d\n", kisi->getId(kisi), kisi->getIsimSoyisim(kisi), kisi->getYas(kisi));
            }

            if (mahalleSayaci < toplamMahalle) {
                printf("    --------------------------------------------------\n\n");
            }
        }
        if (ilceSayaci < toplamIlce) {
            printf("  -------------------------------------------------\n\n");
        }
    }

    while(getchar() != '\n'); //buffer temizle
    printf("\nCikmak icin Enter tusuna basiniz.\n");
    getchar();
    printf("Simulasyon kapatiliyor.\n");
}

void menuYokEt(Menu this) {
    if (this != NULL) free(this);
}

Menu MenuOlustur() {
    Menu this = (Menu)malloc(sizeof(struct MENU));
    this->turSayisiniAl = menuTurSayisiniAl;
    this->baslangicDegerleriniAl = menuBaslangicDegerleriniAl;
    this->durumYazdir = menuDurumYazdir;
    this->ekraniTemizle = menuEkraniTemizle;
    this->sonEkran = menuSonEkran;
    this->yokEt = menuYokEt;
    return this;
}