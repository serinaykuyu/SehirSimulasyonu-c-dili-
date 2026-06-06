#include "Hesaplamalar.h"
#include "DosyaIslemleri.h"
#include <stdlib.h>

void hesaplaMahalleTurAtla(Hesaplamalar this, Mahalle mahalle, int artisOrani) {
    int mevcutNufus = mahalle->kisiSayisi;
    int eklenecekKisi;

    if (artisOrani == 0) {   //0 olursa 1 kişi ekle kuralı vardı
        eklenecekKisi = 1;
    } else {
        eklenecekKisi = (mevcutNufus * artisOrani) - mevcutNufus;
    }

    for (int e = 0; e < eklenecekKisi; e++) {
        int rastgeleYas = rand() % 51;  //0-50 arası rastgele yaş seçme
        Kisi yeniKisi = KisiOlustur(rastgeleKisiGetir(), rastgeleYas);  //direkt kisi sınıfının constructor'u ile oluşturuyorum
        mahalle->kisiEkle(mahalle, yeniKisi);  //direkt mahallenin içinde kişi yapıyor 
                                                //(fonksiyon pointer olduğu için işlem yapılan nesne de yazılır yine (mahalle))
    }

    for (int k = 0; k < mahalle->kisiSayisi; k++) {
        mahalle->kisiler[k]->yaslandir(mahalle->kisiler[k]);  //mahallenin içindeki kişi nesnesindeki yaşlandır fonksiyonu direkt kullanılır
    }
    mahalle->nufusGuncelle(mahalle);
}

void hesaplaSehriBol(Hesaplamalar this, Sehir eskiSehir) {
    Sehir yeniSehir = SehirOlustur(rastgeleSehirGetir(), 0);
    int ilceSayisi = eskiSehir->ilceSayisi;

    if (ilceSayisi > 1) {
        int tasinacakIlceSayisi = ilceSayisi / 2;  //c dilinde de tam bölünmeyince düşük olan sayıya yuvarlandığından 
                                                    //direkt düşük sayıyı yeni şehre atamış oluruz
        for (int i = 0; i < tasinacakIlceSayisi; i++) {
            //eskiSehir nesnesinin "sonIlceyiSil" fonksiyonu ile bir ilçe nesnesi geliyor ve sonra bu nesneyi yenişehire ekliyor
            yeniSehir->ilceEkle(yeniSehir, eskiSehir->sonIlceyiSil(eskiSehir));
        }
    } else if (ilceSayisi == 1) {  //ilçe sayısı 1 ise mevcut şehirde asıl ilçe kalır ve yeni şehre yeni ilçe yapılır
        Ilce eskiIlce = eskiSehir->ilceler[0];
        Ilce yeniIlce = IlceOlustur(rastgeleIlceGetir(), 0);
        yeniSehir->ilceEkle(yeniSehir, yeniIlce);

        int mahalleSayisi = eskiIlce->mahalleSayisi;

        if (mahalleSayisi > 1) {
            int tasinacakMahalle = mahalleSayisi / 2;
            for (int i = 0; i < tasinacakMahalle; i++) {    //mahalle sayısı 2'ye bölünüyorsa direkt iki ilçeye eşit dağıtılır, bölünmüyorsa
                                                            //bölüm sonucu tam sayı değilse küçük olana yuvarlandığından yeni ilçede daha az mahalle olur
                yeniIlce->mahalleEkle(yeniIlce, eskiIlce->sonMahalleyiSil(eskiIlce));
            }
        } else if (mahalleSayisi == 1) {
            Mahalle eskiMahalle = eskiIlce->mahalleler[0];
            Mahalle yeniMahalle = MahalleOlustur(rastgeleMahalleGetir(), 0);  //yeni mahalle üretilir ve ilçeye taşınır
            yeniIlce->mahalleEkle(yeniIlce, yeniMahalle);

            int kisiSayisi = eskiMahalle->kisiSayisi;
            int tasinacakKisi = kisiSayisi / 2;

            for (int i = 0; i < tasinacakKisi; i++) {
                yeniMahalle->kisiEkle(yeniMahalle, eskiMahalle->sonKisiyiSil(eskiMahalle));
            }
        }
    }

    //her nesne kendisi tekrardan nüfusunu günceller
    eskiSehir->nufusGuncelle(eskiSehir);
    yeniSehir->nufusGuncelle(yeniSehir);

    //this nesnesindeki verilerin hepsi teker teker güncellenir
    (*this->sehirSayisiPtr)++;
    (*this->sehirlerPtr) = (Sehir*)realloc((*this->sehirlerPtr), (*this->sehirSayisiPtr) * sizeof(Sehir));
    (*this->sehirlerPtr)[(*this->sehirSayisiPtr) - 1] = yeniSehir;  //yeniSehir kendisini günceller
}

void hesaplaTurAtla(Hesaplamalar this) {
    int baslangicSehirSayisi = *this->sehirSayisiPtr;  //nesnenin içinde tutulana pointer sayesinde bağlanıyor
    Sehir* bolunenSehirler = NULL;
    int bolunenSayisi = 0;

    for (int i = 0; i < baslangicSehirSayisi; i++) {
        Sehir sehir = (*this->sehirlerPtr)[i];

        int nufus = sehir->super->getNufus(sehir->super); //c dilinde kalıtım yok o yüzden super ile üst sınıftan fonksiyonları böyle kullanırız
        int artisOrani = (nufus % 10) + ((nufus / 10) % 10);  //birler ve onlar basamağının toplamı artış oranı olur

        for (int j = 0; j < sehir->ilceSayisi; j++) {
            Ilce ilce = sehir->ilceler[j];
            for (int k = 0; k < ilce->mahalleSayisi; k++) {
                hesaplaMahalleTurAtla(this, ilce->mahalleler[k], artisOrani);
            }
            ilce->nufusGuncelle(ilce);
        }
        sehir->nufusGuncelle(sehir);

        if (sehir->super->getNufus(sehir->super) >= 1000) {  //üst sınıfın fonksiyonu ile 4 basamaktan fazlaysa bölünme işlemi başlatılır
            bolunenSayisi++;
            bolunenSehirler = (Sehir*)realloc(bolunenSehirler, bolunenSayisi * sizeof(Sehir));
            bolunenSehirler[bolunenSayisi - 1] = sehir;
        }
    }

    for (int i = 0; i < bolunenSayisi; i++) {
        hesaplaSehriBol(this, bolunenSehirler[i]);
    }
    if (bolunenSehirler != NULL) free(bolunenSehirler);  //bölünmesi gereken şehir yoksa bu veriyi tutmayı bırakır ve hafıza rahatlar
}

void hesaplamalarYokEt(Hesaplamalar this) {
    if (this != NULL) free(this);  //garbage collector olmadığından biz sileriz
}

Hesaplamalar HesaplamalarOlustur(Sehir** sehirlerPtr, int* sehirSayisiPtr) {
    Hesaplamalar this = (Hesaplamalar)malloc(sizeof(struct HESAPLAMALAR));  //bellekte hesaplamalar yapısının kapladığı alan kadar yer ayırır
                                                                        //bu yerin başlangıç adresini this'e atar, kendini temsil etmesi için
    this->sehirlerPtr = sehirlerPtr;  //sırasıyla az önce yaptığım yeni this nesnesine var olan bilgilerle doldururuz, 
                                                    // direkt this nesnesinden bu verilere erişebilmek için
    this->sehirSayisiPtr = sehirSayisiPtr;
    this->turAtla = hesaplaTurAtla;
    this->yokEt = hesaplamalarYokEt;
    return this;
}
