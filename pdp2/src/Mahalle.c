#include "Mahalle.h"
#include <stdlib.h>

void mahalleKisiEkle(Mahalle this, Kisi kisi) {
    this->kisiSayisi++;
    this->kisiler = (Kisi*)realloc(this->kisiler, this->kisiSayisi * sizeof(Kisi));
    this->kisiler[this->kisiSayisi - 1] = kisi;
}

Kisi mahalleSonKisiyiSil(Mahalle this) {
    if (this->kisiSayisi > 0) {
        Kisi kisi = this->kisiler[this->kisiSayisi - 1];
        this->kisiSayisi--;

        this->kisiler = (Kisi*)realloc(this->kisiler, this->kisiSayisi * sizeof(Kisi)); //dizi güncel boyutuna geçirilir (kısaltılır)
        return kisi;
    }
    return NULL;
}

void mahalleNufusGuncelle(Mahalle this) {
    this->super->setNufus(this->super, this->kisiSayisi);   //mahallenin altında başka nesne olmadığından direkt kişisini günceller (ilçeden farklı)
}

void mahalleYokEt(Mahalle this) {
    if (this == NULL) return;
    for(int i = 0; i < this->kisiSayisi; i++) {
        this->kisiler[i]->yokEt(this->kisiler[i]);  //ilk kendi kişisini siler
    }
    free(this->kisiler);  //adres tutan dizi silinir
    this->super->yokEt(this->super);  //üst sınıfın yıkıcısı kullanılır ve yok edilir
    free(this);
}

Mahalle MahalleOlustur(char* ad, int nufus) {
    Mahalle this = (Mahalle)malloc(sizeof(struct MAHALLE));
    
    this->super = YerlesimOlustur(ad, nufus);   //kalıtım bağlantısı
    this->kisiler = NULL;
    this->kisiSayisi = 0;

    this->kisiEkle = mahalleKisiEkle;
    this->sonKisiyiSil = mahalleSonKisiyiSil;
    this->nufusGuncelle = mahalleNufusGuncelle;
    this->yokEt = mahalleYokEt;

    return this;
}