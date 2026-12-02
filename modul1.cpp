#include "modul1.h"
#include <iomanip>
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

static void kitapSatirYazdir(const Kitap* p) {
    cout << "ID: " << p->id
         << " | Ad: " << p->ad
         << " | Yazar: " << p->yazar
         << " | Sayfa: " << p->sayfa << "\n";
}

void ileriListele(const KitapListesi& l) {
    if (l.adet == 0) {
        cout << "Katalog bos.\n";
        return;
    }
    for (Kitap* p = l.bas; p != NULL; p = p->next) {
        kitapSatirYazdir(p);
    }
}

void geriListele(const KitapListesi& l) {
    if (l.adet == 0) {
        cout << "Katalog bos.\n";
        return;
    }
    for (Kitap* p = l.son; p != NULL; p = p->prev) {
        kitapSatirYazdir(p);
    }
}

void katalogAnalizi(const KitapListesi& l) {
    if (l.adet == 0 || l.bas == NULL) {
        cout << "Katalog bos.\n";
        return;
    }

    long long toplamSayfa = 0;
    const Kitap* enAz = l.bas;
    const Kitap* enCok = l.bas;

    for (Kitap* p = l.bas; p != NULL; p = p->next) {
        toplamSayfa += p->sayfa;
        if (p->sayfa < enAz->sayfa) {
            enAz = p;
        }
        if (p->sayfa > enCok->sayfa) {
            enCok = p;
        }
    }

    double ortalama = static_cast<double>(toplamSayfa) / l.adet;
    cout << "Toplam kitap: " << l.adet << "\n";
    cout << "Toplam sayfa: " << toplamSayfa << "\n";
    cout << "Ortalama sayfa: " << fixed << setprecision(2) << ortalama << "\n";
    cout << "En az sayfali: " << enAz->ad << " (" << enAz->sayfa << " sayfa)\n";
    cout << "En cok sayfali: " << enCok->ad << " (" << enCok->sayfa << " sayfa)\n";
}

void esikUstuListele(const KitapListesi& l, int esik) {
    if (l.adet == 0) {
        cout << "Katalog bos.\n";
        return;
    }
    int bulunan = 0;
    for (Kitap* p = l.bas; p != NULL; p = p->next) {
        if (p->sayfa > esik) {
            kitapSatirYazdir(p);
            bulunan++;
        }
    }
    if (bulunan == 0) {
        cout << "Esigi asan kitap yok.\n";
    }
}

int listedenDiziyeAktar(const KitapListesi& l, Kitap dizi[], int maxAdet) {
    if (maxAdet <= 0) {
        return 0;
    }
    int i = 0;
    for (Kitap* p = l.bas; p != NULL && i < maxAdet; p = p->next) {
        dizi[i] = *p;
        i++;
    }
    return i;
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

void duyuruBaslat(DuyuruListesi& d) {
    d.bas = NULL;
    d.son = NULL;
    d.adet = 0;
}

void duyuruEkle(DuyuruListesi& d, int no, const string& metin) {
    if (no <= 0 || metin.empty()) {
        cout << "Gecersiz duyuru bilgisi (no > 0 ve metin bos olmamali).\n";
        return;
    }

    Duyuru* yeni = new Duyuru;
    yeni->no = no;
    yeni->metin = metin;
    yeni->next = NULL;

    if (d.bas == NULL) {
        d.bas = d.son = yeni;
        yeni->next = yeni;
    } else {
        d.son->next = yeni;
        yeni->next = d.bas;
        d.son = yeni;
    }
    d.adet++;
}

void duyuruTamTur(const DuyuruListesi& d) {
    if (d.bas == NULL) {
        cout << "Duyuru yok.\n";
        return;
    }
    Duyuru* p = d.bas;
    do {
        cout << "[" << p->no << "] " << p->metin << "\n";
        p = p->next;
    } while (p != d.bas);
}

void duyuruTemizle(DuyuruListesi& d) {
    if (d.bas == NULL) {
        return;
    }
    // Dairesel halkayi kirip dogrusal silme yap
    if (d.son != NULL) {
        d.son->next = NULL;
    }
    Duyuru* p = d.bas;
    while (p != NULL) {
        Duyuru* sonraki = p->next;
        delete p;
        p = sonraki;
    }
    d.bas = NULL;
    d.son = NULL;
    d.adet = 0;
}
