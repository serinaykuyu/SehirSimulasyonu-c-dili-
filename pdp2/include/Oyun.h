#ifndef OYUN_H
#define OYUN_H
#include "Sehir.h"

typedef struct OYUN* Oyun;

struct OYUN {
    Sehir* sehirler;
    int sehirSayisi;
    
    void (*sehirleriOlustur)(Oyun, char* girdiler);    //aldığımız veriler ile (program başı) ilk şehirleri oluşturma
    void (*yokEt)(Oyun);
};

Oyun OyunOlustur();

#endif