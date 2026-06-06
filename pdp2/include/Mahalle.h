#ifndef MAHALLE_H
#define MAHALLE_H
#include "Yerlesim.h"
#include "Kisi.h"

typedef struct MAHALLE* Mahalle;

struct MAHALLE {
    Yerlesim super;
    Kisi* kisiler;
    int kisiSayisi;
    
    void (*kisiEkle)(Mahalle, Kisi);
    Kisi (*sonKisiyiSil)(Mahalle);
    void (*nufusGuncelle)(Mahalle);
    void (*yokEt)(Mahalle);
};

Mahalle MahalleOlustur(char* ad, int nufus);

#endif