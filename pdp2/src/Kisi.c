#include "Kisi.h"
#include <stdlib.h>
#include <string.h>

static int globalIdSayaci = 1;

//nesnenin verilerine erişme:
int kisiGetId(Kisi this) { return this->id; }
char* kisiGetIsimSoyisim(Kisi this) { return this->isimSoyisim; }
int kisiGetYas(Kisi this) { return this->yas; }

void kisiYaslandir(Kisi this) { this->yas++; }

void kisiYokEt(Kisi this) {
    if (this == NULL) return;

    free(this->isimSoyisim);  //isim için ayrı yer kullandığım için ilk orayı siliyorum
    free(this);  //sonra nesnenin kendisini
}

Kisi KisiOlustur(char* isimSoyisim, int yas) {
    Kisi this = (Kisi)malloc(sizeof(struct KISI));

    this->id = globalIdSayaci++;  //üretilen her kişiye özel id, her biri üretildiğinde +1 olur
    this->isimSoyisim = (char*)malloc(strlen(isimSoyisim) + 1);  //isim ver soyisim için ayrı yer ayırarak tuttum

    strcpy(this->isimSoyisim, isimSoyisim);  //strcpy ile isimleri yeni yere kopyalıyor
    this->yas = yas;

    //nesnenin fonksiyonlara bağlanması
    this->getId = kisiGetId;
    this->getIsimSoyisim = kisiGetIsimSoyisim;
    this->getYas = kisiGetYas;
    this->yaslandir = kisiYaslandir;
    this->yokEt = kisiYokEt;

    return this;
}