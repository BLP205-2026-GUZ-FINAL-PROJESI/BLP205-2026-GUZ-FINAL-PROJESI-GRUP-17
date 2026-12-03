#ifndef MODUL4_H
#define MODUL4_H

#include <string>

const int MAKS_BINA = 10;
const int SONSUZ_MESAFE = 999999;

// Kampus binalarini ve komsuluk matrisini tutan graf yapisi
struct KampusGraf {
    int binaSayisi;
    std::string binaAdlari[MAKS_BINA];
    int komsulukMatrisi[MAKS_BINA][MAKS_BINA];
};

// Graf olusturma ve ornek veri yukleme
void grafSifirla(KampusGraf& graf);
bool grafKenarEkle(KampusGraf& graf, int kaynak, int hedef, int mesafe);
void ornekKampusVerisiYukle(KampusGraf& graf);
bool grafBosMu(const KampusGraf& graf);
void binaListesiniYazdir(const KampusGraf& graf);

// Graf gosterim, gezinme ve en kisa rota fonksiyonlari
void komsulukMatrisiniYazdir(const KampusGraf& graf);
void grafBFS(const KampusGraf& graf, int baslangicIndis);
void grafDFS(const KampusGraf& graf, int baslangicIndis);
void dijkstraEnKisaRota(const KampusGraf& graf, int baslangicIndis, int hedefIndis);

// Modul 4 alt menusu
void modul4Menu(KampusGraf& graf);

#endif
