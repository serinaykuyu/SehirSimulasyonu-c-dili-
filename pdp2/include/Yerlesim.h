#ifndef YERLESIM_H
#define YERLESIM_H
typedef struct YERLESIM* Yerlesim;

struct YERLESIM {
    char* ad;
    int nufus;
    
    char* (*getAd)(Yerlesim);
    int (*getNufus)(Yerlesim);
    void (*setNufus)(Yerlesim, int);
    void (*yokEt)(Yerlesim);
};

Yerlesim YerlesimOlustur(char* ad, int nufus);

#endif