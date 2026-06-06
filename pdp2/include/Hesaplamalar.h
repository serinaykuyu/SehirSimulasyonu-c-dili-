#ifndef HESAPLAMALAR_H
#define HESAPLAMALAR_H
#include "Sehir.h"

typedef struct HESAPLAMALAR* Hesaplamalar;

struct HESAPLAMALAR {
    Sehir** sehirlerPtr; 
    int* sehirSayisiPtr;
    
    void (*turAtla)(Hesaplamalar);
    void (*yokEt)(Hesaplamalar);
};

Hesaplamalar HesaplamalarOlustur(Sehir** sehirlerPtr, int* sehirSayisiPtr);

#endif