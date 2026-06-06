#include "Sehir.h"
#include <stdlib.h>

void sehirIlceEkle(Sehir this, Ilce ilce) {
    this->ilceSayisi++;
    this->ilceler = (Ilce*)realloc(this->ilceler, this->ilceSayisi * sizeof(Ilce));  //ilceler stringinin yeni halini atar
    this->ilceler[this->ilceSayisi - 1] = ilce;
}

Ilce sehirSonIlceyiSil(Sehir this) {
    if (this->ilceSayisi > 0) {
        Ilce i = this->ilceler[this->ilceSayisi - 1];
        this->ilceSayisi--;
        if (this->ilceSayisi == 0) {
            free(this->ilceler);
            this->ilceler = NULL;
        } else {
            this->ilceler = (Ilce*)realloc(this->ilceler, this->ilceSayisi * sizeof(Ilce));
        }
        return i;
    }
    return NULL;
}

void sehirNufusGuncelle(Sehir this) {
    int toplamNufus = 0;
    for (int i = 0; i < this->ilceSayisi; i++) {
        this->ilceler[i]->nufusGuncelle(this->ilceler[i]); //ilçeleri güncelle
        toplamNufus += this->ilceler[i]->super->getNufus(this->ilceler[i]->super);
    }
    this->super->setNufus(this->super, toplamNufus);
}

void sehirYokEt(Sehir this) {
    if (this == NULL) return;
    for (int i = 0; i < this->ilceSayisi; i++) {
        this->ilceler[i]->yokEt(this->ilceler[i]);
    }
    if (this->ilceler != NULL) free(this->ilceler);
    this->super->yokEt(this->super);
    free(this);
}

Sehir SehirOlustur(char* ad, int nufus) {
    Sehir this = (Sehir)malloc(sizeof(struct SEHIR));
    this->super = YerlesimOlustur(ad, nufus);
    this->ilceler = NULL;
    this->ilceSayisi = 0;

    this->ilceEkle = sehirIlceEkle;
    this->sonIlceyiSil = sehirSonIlceyiSil;
    this->nufusGuncelle = sehirNufusGuncelle;
    this->yokEt = sehirYokEt;

    return this;
}