#ifndef MENU_H
#define MENU_H
#include "Sehir.h"

typedef struct MENU* Menu;

struct MENU {
    int (*turSayisiniAl)(Menu);
    void (*baslangicDegerleriniAl)(Menu, char* buffer, int boyut);
    void (*durumYazdir)(Menu, const char* baslik, Sehir* sehirler, int sehirSayisi);  //turların son durumları
    void (*ekraniTemizle)(Menu);
    void (*sonEkran)(Menu, Sehir* sehirler, int sehirSayisi);  //şehir seçip kişileri sıralama kısmı
    void (*yokEt)(Menu);
};

Menu MenuOlustur();

#endif