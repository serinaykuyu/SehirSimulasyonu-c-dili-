#ifndef ILCE_H
#define ILCE_H
#include "Yerlesim.h"
#include "Mahalle.h"

typedef struct ILCE* Ilce;

struct ILCE {
    Yerlesim super;
    Mahalle* mahalleler;
    int mahalleSayisi;
    
    void (*mahalleEkle)(Ilce, Mahalle);
    Mahalle (*sonMahalleyiSil)(Ilce);
    void (*nufusGuncelle)(Ilce);
    void (*yokEt)(Ilce);
};

Ilce IlceOlustur(char* ad, int nufus);

#endif