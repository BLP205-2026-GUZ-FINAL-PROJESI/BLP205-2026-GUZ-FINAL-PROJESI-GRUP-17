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
void listeyiTemizle(KitapListesi& l);

#endif
