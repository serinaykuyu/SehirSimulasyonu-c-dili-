#include "DosyaIslemleri.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERI 15000 //dosyamda 10000 veri oluşturdum ama daha fazla yer ayırdım

typedef struct {  //veriler.txt de bulunan verilerin sayıları (buna göre oluşturulan dizilerin uzunluk sayıları ayarlanıyor, ben böyle yaptım)
    char sehir[50];
    char ilce[50];
    char mahalle[50];
    char kisi[50];
} FakerVeri;

static FakerVeri veriler[MAX_VERI];
static int veriSayisi = 0;

void verileriYukle(const char* dosyaAdi) {
    FILE* dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) {
        printf("%s dosyasi bulunamadi, lutfen programin calistigi yerde dosyanin bulunduguna emin olun.\n", dosyaAdi);
        exit(1);
    }

    char satir[256];  //verilerin olduğu dizinin büyüklüğünü 256 olarak ayarladım, elimde o kadar veri yok ama fazlası iyidir diye az daha büyük yaptım
    while (fgets(satir, sizeof(satir), dosya) != NULL && veriSayisi < MAX_VERI) {
        satir[strcspn(satir, "\n")] = 0; //dosyayı gezerek satır sonlarındaki enter kısmını siliyor her şey 1 satır oluyor
        
        char* token = strtok(satir, "#");   //strtok ile # olan kısımları bölebiliyoruz
        if (token) strcpy(veriler[veriSayisi].sehir, token);  //bulduğumuz veri sayısı kadar verileri "veriler" içinde tutmaya yarıyor
        
        token = strtok(NULL, "#");
        if (token) strcpy(veriler[veriSayisi].ilce, token);
        
        token = strtok(NULL, "#");
        if (token) strcpy(veriler[veriSayisi].mahalle, token);
        
        token = strtok(NULL, "#");
        if (token) strcpy(veriler[veriSayisi].kisi, token);
        
        veriSayisi++;
    }
    fclose(dosya);
}

//yüklenen veriler arasından rastgele seçim yapan fonksiyonlar (isimler vb için)
char* rastgeleSehirGetir() { return veriler[rand() % veriSayisi].sehir; }
char* rastgeleIlceGetir() { return veriler[rand() % veriSayisi].ilce; }
char* rastgeleMahalleGetir() { return veriler[rand() % veriSayisi].mahalle; }
char* rastgeleKisiGetir() { return veriler[rand() % veriSayisi].kisi; }