#ifndef KISI_H
#define KISI_H
typedef struct KISI* Kisi;

struct KISI {
    int id;
    char* isimSoyisim;
    int yas;
    
    int (*getId)(Kisi);
    char* (*getIsimSoyisim)(Kisi);
    int (*getYas)(Kisi);
    void (*yaslandir)(Kisi);
    void (*yokEt)(Kisi);
};

Kisi KisiOlustur(char* isimSoyisim, int yas);

#endif