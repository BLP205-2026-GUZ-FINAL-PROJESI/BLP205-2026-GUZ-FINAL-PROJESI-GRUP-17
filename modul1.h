#ifndef MODUL1_H
#define MODUL1_H

#include <string>

// Cift yonlu bagli liste dugumu (kitap kaydi)
struct Kitap {
    int id;
    std::string ad;
    std::string yazar;
    int sayfa;
    Kitap* next;
    Kitap* prev;
};

// Kitap katalogunu yoneten liste yapisi
struct KitapListesi {
    Kitap* bas;
    Kitap* son;
    int adet;
};

// Temel liste baslatma, arama, basa/sona ekleme ve bellek temizleme
void listeBaslat(KitapListesi& l);
Kitap* kitapDugumuOlustur(int id, const std::string& ad, const std::string& yazar, int sayfa);
Kitap* kitapBul(const KitapListesi& l, int id);
bool kitapBasaEkle(KitapListesi& l, int id, const std::string& ad, const std::string& yazar, int sayfa);
bool kitapSonaEkle(KitapListesi& l, int id, const std::string& ad, const std::string& yazar, int sayfa);
bool kitapOncesineEkle(KitapListesi& l, int hedefId, int id, const std::string& ad, const std::string& yazar, int sayfa);
bool kitapSil(KitapListesi& l, int id);
void ileriListele(const KitapListesi& l);
void geriListele(const KitapListesi& l);
void katalogAnalizi(const KitapListesi& l);
void esikUstuListele(const KitapListesi& l, int esik);
void listeyiTemizle(KitapListesi& l);
int listedenDiziyeAktar(const KitapListesi& l, Kitap dizi[], int maxAdet);

#endif
