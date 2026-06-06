#ifndef SEHIR_H
#define SEHIR_H
#include "Yerlesim.h"
#include "Ilce.h"

typedef struct SEHIR* Sehir;

struct SEHIR {
    Yerlesim super;  //yerleşimden alır
    Ilce* ilceler;
    int ilceSayisi;
    
    void (*ilceEkle)(Sehir, Ilce);
    Ilce (*sonIlceyiSil)(Sehir);
    void (*nufusGuncelle)(Sehir);
    void (*yokEt)(Sehir);
};

Sehir SehirOlustur(char* ad, int nufus);

#endif