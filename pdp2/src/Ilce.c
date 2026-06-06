#include "Ilce.h"
#include <stdlib.h>

void ilceMahalleEkle(Ilce this, Mahalle mahalle) {  //var olan mahalleyi kullanabilmek için
    this->mahalleSayisi++;
    this->mahalleler = (Mahalle*)realloc(this->mahalleler, this->mahalleSayisi * sizeof(Mahalle));  //burada olan mahalleler listesini 
                                                                            //var olan mahallenin boyutuna göre ayarlıyor aynı olması için
    this->mahalleler[this->mahalleSayisi - 1] = mahalle;
}

Mahalle ilceSonMahalleyiSil(Ilce this) {
    if (this->mahalleSayisi > 0) {  //burada tanımdalığım mahalle nesnesinden çıkartıyorum
        Mahalle mahalle = this->mahalleler[this->mahalleSayisi - 1];
        this->mahalleSayisi--;

        if (this->mahalleSayisi == 0) { //son mahalleyi siliyorsak null'a eşitleme yapılır
            free(this->mahalleler);
            this->mahalleler = NULL;

        } else { //son mahalleyi silmemişsek
            this->mahalleler = (Mahalle*)realloc(this->mahalleler, this->mahalleSayisi * sizeof(Mahalle));  //yeni mahalle sayısını kullanıp azaltma
        }
        return mahalle;
    }
    return NULL;  //ilçe zaten boşsa
}

void ilceNufusGuncelle(Ilce this) {
    int toplamNufus = 0;
    for (int i = 0; i < this->mahalleSayisi; i++) {
        this->mahalleler[i]->nufusGuncelle(this->mahalleler[i]); //mahallenin nüfusu güncel mi diye kontrol ilk
        toplamNufus += this->mahalleler[i]->super->getNufus(this->mahalleler[i]->super);
    }
    this->super->setNufus(this->super, toplamNufus);  //javadan farklı olarak kalıtım yerine super ile üst sınıfa erişip güncelliyoruz
}

void ilceYokEt(Ilce this) {
    if (this == NULL) return;
    for (int i = 0; i < this->mahalleSayisi; i++) {  //ilçeyi yok etmeden önce mahalle nesnelerini yok ediyoruz
        this->mahalleler[i]->yokEt(this->mahalleler[i]);
    }
    if (this->mahalleler != NULL) free(this->mahalleler);  //nesneler yok oldu ama burada o nesneleri tutan listeyi bu satırda yok ederiz

    this->super->yokEt(this->super); //üst sınıftan da siliyoruz
    free(this);
}

Ilce IlceOlustur(char* ad, int nufus) {
    Ilce this = (Ilce)malloc(sizeof(struct ILCE));  //nesne için bellekte yer ayırma

    this->super = YerlesimOlustur(ad, nufus);  //ilçe ile üst nesne olan yerlesim'in bağlandığı yer
    this->mahalleler = NULL;
    this->mahalleSayisi = 0;

    //direkt nesne üzerinden fonksiyonları kullanabilmek için:
    this->mahalleEkle = ilceMahalleEkle;
    this->sonMahalleyiSil = ilceSonMahalleyiSil;
    this->nufusGuncelle = ilceNufusGuncelle;
    this->yokEt = ilceYokEt;

    return this;
}