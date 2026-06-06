#ifndef DOSYA_ISLEMLERI_H
#define DOSYA_ISLEMLERI_H

void verileriYukle(const char* dosyaAdi);  //program çalıştığında veriler.txt dosyasından verileri okumak için çalıştırılır

//veri getirme fonksiyonları:
char* rastgeleSehirGetir();
char* rastgeleIlceGetir();
char* rastgeleMahalleGetir();
char* rastgeleKisiGetir();

#endif