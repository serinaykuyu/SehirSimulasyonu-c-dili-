#include "Yerlesim.h"
#include <stdlib.h>
#include <string.h>

char* yerlesimGetAd(Yerlesim this) { return this->ad; }
int yerlesimGetNufus(Yerlesim this) { return this->nufus; }
void yerlesimSetNufus(Yerlesim this, int nufus) { this->nufus = nufus; }

void yerlesimYokEt(Yerlesim this) {
    if (this == NULL) return;
    free(this->ad);
    free(this);
}

Yerlesim YerlesimOlustur(char* ad, int nufus) {
    Yerlesim this = (Yerlesim)malloc(sizeof(struct YERLESIM));
    this->ad = (char*)malloc(strlen(ad) + 1);  //strlen this ad stringinin uzunluğunu bizde bulunan ad'a göre ayarlar
    strcpy(this->ad, ad);   //adları this ad'a taşır, artık orda tutuluyor
    this->nufus = nufus;

    this->getAd = yerlesimGetAd;
    this->getNufus = yerlesimGetNufus;
    this->setNufus = yerlesimSetNufus;
    this->yokEt = yerlesimYokEt;

    return this;
}