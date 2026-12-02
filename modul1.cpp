#include "modul1.h"
#include <iostream>

using namespace std;

// Metin alanlarinin bos veya ayirac karakteri icermedigini kontrol eder
static bool metinAlaniGecerliMi(const string& metin) {
    return !metin.empty() && metin.find('|') == string::npos;
}

// Kitap kaydi icin tum alanlarin gecerli olup olmadigini dogrular
static bool kitapVerisiGecerliMi(int id, const string& ad, const string& yazar, int sayfa) {
    if (id <= 0 || sayfa <= 0) {
        return false;
    }
    return metinAlaniGecerliMi(ad) && metinAlaniGecerliMi(yazar);
}

void listeBaslat(KitapListesi& l) {
    l.bas = NULL;
    l.son = NULL;
    l.adet = 0;
}

Kitap* kitapDugumuOlustur(int id, const string& ad, const string& yazar, int sayfa) {
    Kitap* yeni = new Kitap;
    yeni->id = id;
    yeni->ad = ad;
    yeni->yazar = yazar;
    yeni->sayfa = sayfa;
    yeni->next = NULL;
    yeni->prev = NULL;
    return yeni;
}

Kitap* kitapBul(const KitapListesi& l, int id) {
    for (Kitap* p = l.bas; p != NULL; p = p->next) {
        if (p->id == id) {
            return p;
        }
    }
    return NULL;
}

bool kitapBasaEkle(KitapListesi& l, int id, const string& ad, const string& yazar, int sayfa) {
    if (!kitapVerisiGecerliMi(id, ad, yazar, sayfa)) {
        cout << "Gecersiz kitap bilgisi (ID/sayfa > 0 olmali, bosluk veya '|' olmamali).\n";
        return false;
    }
    if (kitapBul(l, id) != NULL) {
        cout << "Hata: Bu ID zaten mevcut.\n";
        return false;
    }

    Kitap* yeni = kitapDugumuOlustur(id, ad, yazar, sayfa);
    if (l.bas == NULL) {
        l.bas = l.son = yeni;
    } else {
        yeni->next = l.bas;
        l.bas->prev = yeni;
        l.bas = yeni;
    }
    l.adet++;
    return true;
}

bool kitapSonaEkle(KitapListesi& l, int id, const string& ad, const string& yazar, int sayfa) {
    if (!kitapVerisiGecerliMi(id, ad, yazar, sayfa)) {
        cout << "Gecersiz kitap bilgisi (ID/sayfa > 0 olmali, bosluk veya '|' olmamali).\n";
        return false;
    }
    if (kitapBul(l, id) != NULL) {
        cout << "Hata: Bu ID zaten mevcut.\n";
        return false;
    }

    Kitap* yeni = kitapDugumuOlustur(id, ad, yazar, sayfa);
    if (l.bas == NULL) {
        l.bas = l.son = yeni;
    } else {
        l.son->next = yeni;
        yeni->prev = l.son;
        l.son = yeni;
    }
    l.adet++;
    return true;
}

bool kitapOncesineEkle(KitapListesi& l, int hedefId, int id, const string& ad, const string& yazar, int sayfa) {
    Kitap* hedef = kitapBul(l, hedefId);
    if (hedef == NULL) {
        cout << "Hata: Hedef kitap ID bulunamadi.\n";
        return false;
    }
    if (!kitapVerisiGecerliMi(id, ad, yazar, sayfa)) {
        cout << "Gecersiz kitap bilgisi (ID/sayfa > 0 olmali, bosluk veya '|' olmamali).\n";
        return false;
    }
    if (kitapBul(l, id) != NULL) {
        cout << "Hata: Bu ID zaten mevcut.\n";
        return false;
    }
    if (hedef == l.bas) {
        return kitapBasaEkle(l, id, ad, yazar, sayfa);
    }

    Kitap* yeni = kitapDugumuOlustur(id, ad, yazar, sayfa);
    // Hedefin prev baglantisi degismeden once yeni dugumu araya bagla
    yeni->next = hedef;
    yeni->prev = hedef->prev;
    hedef->prev->next = yeni;
    hedef->prev = yeni;
    l.adet++;
    return true;
}

bool kitapSil(KitapListesi& l, int id) {
    Kitap* h = kitapBul(l, id);
    if (h == NULL) {
        cout << "Kitap bulunamadi.\n";
        return false;
    }

    if (h->prev != NULL) {
        h->prev->next = h->next;
    } else {
        l.bas = h->next;
    }

    if (h->next != NULL) {
        h->next->prev = h->prev;
    } else {
        l.son = h->prev;
    }

    delete h;
    l.adet--;
    return true;
}

void listeyiTemizle(KitapListesi& l) {
    Kitap* p = l.bas;
    while (p != NULL) {
        Kitap* sonraki = p->next;
        delete p;
        p = sonraki;
    }
    l.bas = NULL;
    l.son = NULL;
    l.adet = 0;
}
