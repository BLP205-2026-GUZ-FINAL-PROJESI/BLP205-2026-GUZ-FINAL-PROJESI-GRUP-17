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

// Tek yonlu dairesel bagli liste dugumu (duyuru kaydi)
struct Duyuru {
    int no;
    std::string metin;
    Duyuru* next;
};

// Duyurulari yoneten dairesel liste yapisi (son->next her zaman bas'i gosterir)
struct DuyuruListesi {
    Duyuru* bas;
    Duyuru* son;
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

// Tek yonlu dairesel duyuru listesi islemleri
void duyuruBaslat(DuyuruListesi& d);
void duyuruEkle(DuyuruListesi& d, int no, const std::string& metin);
void duyuruTamTur(const DuyuruListesi& d);
void duyuruTemizle(DuyuruListesi& d);

// Dosya islemleri
bool katalogDosyayaYaz(const KitapListesi& l, const std::string& dosyaAdi);
bool katalogDosyadanOkuYazdir(const std::string& dosyaAdi);

// Menu ve baslangic ornek verisi
void modul1Menu(KitapListesi& kitaplar, DuyuruListesi& duyurular);
void ornekVeriYukle(KitapListesi& kitaplar, DuyuruListesi& duyurular);

#endif
