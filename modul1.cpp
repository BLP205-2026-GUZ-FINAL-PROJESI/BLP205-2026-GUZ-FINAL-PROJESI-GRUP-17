#include "modul1.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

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

// Heap bellekte yeni kitap dugumu olusturur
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

// Bastan sona O(n) dogrusal arama ile kitabi bulur; yoksa NULL doner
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
        // Liste bossa ilk ve son dugum ayni olur
        l.bas = l.son = yeni;
    } else {
        // Yeni dugumu mevcut bas dugumun onune bagla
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
        // Liste bossa tek eleman hem bas hem sondur
        l.bas = l.son = yeni;
    } else {
        // son pointer'i sayesinde sona ekleme O(1) olur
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
        // Hedef ilk dugumse basa ekleme ile ayni durumdur
        return kitapBasaEkle(l, id, ad, yazar, sayfa);
    }

    Kitap* yeni = kitapDugumuOlustur(id, ad, yazar, sayfa);
    // Sira onemli: hedef->prev degismeden once yeni dugumun iki bagini kur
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

    // Sol baglanti: ilk dugum degilse onceki dugumu sonrakine bagla, ilk ise bas'i kaydir
    if (h->prev != NULL) {
        h->prev->next = h->next;
    } else {
        l.bas = h->next;
    }

    // Sag baglanti: son dugum degilse sonraki dugumun prev'ini guncelle, son ise son'u geri al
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

// bas dugumden next ile bastan sona listeler
void ileriListele(const KitapListesi& l) {
    cout << "\n--- KITAP KATALOGU (ILERI) ---\n";
    if (l.adet == 0) {
        cout << "Katalog bos.\n";
        cout << "------------------------------\n";
        return;
    }
    for (Kitap* p = l.bas; p != NULL; p = p->next) {
        kitapSatirYazdir(p);
    }
    cout << "------------------------------\n";
}

// son dugumden prev ile sondan basa listeler
void geriListele(const KitapListesi& l) {
    cout << "\n--- KITAP KATALOGU (GERI) ---\n";
    if (l.adet == 0) {
        cout << "Katalog bos.\n";
        cout << "-----------------------------\n";
        return;
    }
    for (Kitap* p = l.son; p != NULL; p = p->prev) {
        kitapSatirYazdir(p);
    }
    cout << "-----------------------------\n";
}

void katalogAnalizi(const KitapListesi& l) {
    cout << "\n--- KATALOG ANALIZI ---\n";
    if (l.adet == 0 || l.bas == NULL) {
        cout << "Katalog bos.\n";
        cout << "-----------------------\n";
        return;
    }

    // Tek geciste O(n) toplam, en az ve en cok sayfali kitabi bul
    int toplamSayfa = 0;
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

    // Tam sayi bolmesini onlemek icin (double) donusumu yapilir
    double ortalama = (double)toplamSayfa / l.adet;
    cout << "Toplam kitap   : " << l.adet << "\n";
    cout << "Toplam sayfa   : " << toplamSayfa << "\n";
    cout << "Ortalama sayfa : " << fixed << setprecision(2) << ortalama << "\n";
    cout << "En az sayfali  : " << enAz->ad << " (" << enAz->sayfa << " sayfa)\n";
    cout << "En cok sayfali : " << enCok->ad << " (" << enCok->sayfa << " sayfa)\n";
    cout << "-----------------------\n";
}

void esikUstuListele(const KitapListesi& l, int esik) {
    cout << "\n--- ESIK USTU KITAPLAR (>" << esik << ") ---\n";
    if (l.adet == 0) {
        cout << "Katalog bos.\n";
        cout << "----------------------------------\n";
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
    cout << "----------------------------------\n";
}

int listedenDiziyeAktar(const KitapListesi& l, Kitap dizi[], int maxAdet) {
    if (maxAdet <= 0) {
        return 0;
    }
    // Modul 3 siralama yaparken orijinal listeyi bozmamak icin kopya dizi uretir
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
        // Silinen dugumun next alanina erismemek icin once sonraki adresi sakla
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
        // Ilk duyuruda dugum dairesellik icin kendisini gosterir
        d.bas = d.son = yeni;
        yeni->next = yeni;
    } else {
        // Yeni son dugum her zaman bas'i gosterir
        d.son->next = yeni;
        yeni->next = d.bas;
        d.son = yeni;
    }
    d.adet++;
}

void duyuruTamTur(const DuyuruListesi& d) {
    cout << "\n--- DUYURU PANOSU (TAM TUR) ---\n";
    if (d.bas == NULL) {
        cout << "Duyuru yok.\n";
        cout << "-------------------------------\n";
        return;
    }
    // do-while kullanilir cunku baslangicta p == d.bas; bas'a donunce durur (sonsuz dongu olmaz)
    Duyuru* p = d.bas;
    do {
        cout << "[" << p->no << "] " << p->metin << "\n";
        p = p->next;
    } while (p != d.bas);
    cout << "-------------------------------\n";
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

// Metnin yalnizca rakamlardan olusan pozitif bir tamsayi olup olmadigini kontrol eder
static bool pozitifSayiyaCevir(const string& s, int& sonuc) {
    if (s.empty()) {
        return false;
    }
    stringstream ss(s);
    int deger = 0;
    char ekstra = '\0';
    if (!(ss >> deger) || (ss >> ekstra) || deger <= 0) {
        return false;
    }
    sonuc = deger;
    return true;
}

// Kitaplari id|ad|yazar|sayfa formatinda dosyaya yazar
bool katalogDosyayaYaz(const KitapListesi& l, const string& dosyaAdi) {
    ofstream f(dosyaAdi.c_str());
    if (!f) {
        cout << "Dosya acilamadi: " << dosyaAdi << "\n";
        return false;
    }
    for (Kitap* p = l.bas; p != NULL; p = p->next) {
        f << p->id << '|' << p->ad << '|' << p->yazar << '|' << p->sayfa << '\n';
    }
    f.close();
    cout << "Katalog dosyaya yazildi: " << dosyaAdi << "\n";
    return true;
}

bool katalogDosyadanOkuYazdir(const string& dosyaAdi) {
    cout << "\n--- DOSYA KAYITLARI ---\n";
    ifstream f(dosyaAdi.c_str());
    if (!f) {
        cout << "Dosya bulunamadi: " << dosyaAdi << "\n";
        cout << "-----------------------\n";
        return false;
    }

    string satir;
    int gecerliSayac = 0;
    int toplamSatir = 0;
    while (getline(f, satir)) {
        if (!satir.empty() && satir[satir.size() - 1] == '\r') {
            satir.erase(satir.size() - 1);
        }
        if (satir.empty()) {
            continue;
        }
        toplamSatir++;

        // Satiri '|' ayiracina gore 4 alana bolup dogrular ve ekrana yazdirir
        stringstream ss(satir);
        string idS, ad, yazar, sayfaS;
        if (!getline(ss, idS, '|') || !getline(ss, ad, '|') ||
            !getline(ss, yazar, '|') || !getline(ss, sayfaS)) {
            cout << "Uyari: Bozuk satir atlandi.\n";
            continue;
        }

        int id = 0;
        int sayfa = 0;
        if (!pozitifSayiyaCevir(idS, id) || !pozitifSayiyaCevir(sayfaS, sayfa) ||
            ad.empty() || yazar.empty()) {
            cout << "Uyari: Gecersiz kayit satiri atlandi.\n";
            continue;
        }

        cout << "ID: " << id
             << " | Ad: " << ad
             << " | Yazar: " << yazar
             << " | Sayfa: " << sayfa << "\n";
        gecerliSayac++;
    }
    f.close();

    if (toplamSatir == 0) {
        cout << "Dosya bos.\n";
    } else if (gecerliSayac == 0) {
        cout << "Gecerli kayit bulunamadi.\n";
    }
    cout << "-----------------------\n";
    return true;
}

// Kullanicidan pozitif tamsayi okur; hata veya <= 0 durumunda false doner
static bool pozitifTamSayiAl(const string& istem, int& deger) {
    cout << istem;
    if (!(cin >> deger)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Gecersiz sayi girisi.\n";
        return false;
    }
    cin.ignore(10000, '\n');
    if (deger <= 0) {
        cout << "Deger pozitif olmalidir.\n";
        return false;
    }
    return true;
}

// Kullanicidan bos olmayan ve '|' icermeyen metin satiri okur
static bool metinSatirAl(const string& istem, string& deger) {
    cout << istem;
    if (!getline(cin, deger) || deger.empty()) {
        cout << "Metin alani bos birakilamaz.\n";
        return false;
    }
    if (deger.find('|') != string::npos) {
        cout << "Hata: '|' karakteri kullanilamaz.\n";
        return false;
    }
    return true;
}

// Kitap ekleme secenekleri icin ortak girdi okuma yardimcisi
static bool kitapBilgisiAl(int& id, string& ad, string& yazar, int& sayfa) {
    if (!pozitifTamSayiAl("Kitap ID: ", id)) return false;
    if (!metinSatirAl("Kitap adi: ", ad)) return false;
    if (!metinSatirAl("Yazar adi: ", yazar)) return false;
    if (!pozitifTamSayiAl("Sayfa sayisi: ", sayfa)) return false;
    return true;
}

void ornekVeriYukle(KitapListesi& kitaplar, DuyuruListesi& duyurular) {
    const int ids[5] = {101, 102, 103, 104, 105};
    const char* adlar[5] = {
        "Veri Yapilari",
        "C++ Programlama",
        "Algoritma Analizi",
        "Veritabani Sistemleri",
        "Isletim Sistemleri"
    };
    const char* yazarlar[5] = {
        "Ali Yilmaz",
        "Ayse Kaya",
        "Mehmet Demir",
        "Zeynep Arslan",
        "Can Ozturk"
    };
    const int sayfalar[5] = {350, 420, 510, 280, 600};

    for (int i = 0; i < 5; i++) {
        if (kitapBul(kitaplar, ids[i]) == NULL) {
            kitapSonaEkle(kitaplar, ids[i], adlar[i], yazarlar[i], sayfalar[i]);
        }
    }

    if (duyurular.adet == 0) {
        duyuruEkle(duyurular, 1, "Kutuphane cumartesi gunleri 09:00-17:00 arasi aciktir.");
        duyuruEkle(duyurular, 2, "Yeni donem veri yapilari kitaplari raflara eklendi.");
        duyuruEkle(duyurular, 3, "Sinav haftasinda okuma salonu 24 saat acik olacaktir.");
    }
}

void modul1Menu(KitapListesi& kitaplar, DuyuruListesi& duyurular) {
    int secim = -1;
    while (true) {
        cout << "\n=== MODUL 1: KATALOG VE DUYURULAR ===\n"
             << " 1. Kitap basa ekle\n"
             << " 2. Kitap sona ekle\n"
             << " 3. Kitabi hedef ID oncesine ekle\n"
             << " 4. Kitap sil (ID ile)\n"
             << " 5. Ileri listele\n"
             << " 6. Geri listele\n"
             << " 7. Katalog analizi\n"
             << " 8. Sayfa esigini asan kitaplar\n"
             << " 9. Duyuru ekle\n"
             << "10. Duyurulari goster (tam tur)\n"
             << "11. Katalogu dosyaya yaz\n"
             << "12. Dosyadan oku ve goster\n"
             << " 0. Ana menuye don\n"
             << "Secim: ";

        // Sayi yerine harf girilirse sonsuz donguyu onlemek icin tamponu temizle
        if (!(cin >> secim)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Gecersiz secim, tekrar deneyin.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        if (secim == 0) {
            break;
        }

        int id = 0, hedefId = 0, sayfa = 0, esik = 0, duyuruNo = 0;
        string ad, yazar, metin;

        switch (secim) {
            case 1:
                if (kitapBilgisiAl(id, ad, yazar, sayfa)) {
                    kitapBasaEkle(kitaplar, id, ad, yazar, sayfa);
                }
                break;
            case 2:
                if (kitapBilgisiAl(id, ad, yazar, sayfa)) {
                    kitapSonaEkle(kitaplar, id, ad, yazar, sayfa);
                }
                break;
            case 3:
                if (pozitifTamSayiAl("Hedef kitap ID: ", hedefId) &&
                    kitapBilgisiAl(id, ad, yazar, sayfa)) {
                    kitapOncesineEkle(kitaplar, hedefId, id, ad, yazar, sayfa);
                }
                break;
            case 4:
                if (pozitifTamSayiAl("Silinecek kitap ID: ", id)) {
                    kitapSil(kitaplar, id);
                }
                break;
            case 5:
                ileriListele(kitaplar);
                break;
            case 6:
                geriListele(kitaplar);
                break;
            case 7:
                katalogAnalizi(kitaplar);
                break;
            case 8:
                if (pozitifTamSayiAl("Sayfa esigi: ", esik)) {
                    esikUstuListele(kitaplar, esik);
                }
                break;
            case 9:
                if (pozitifTamSayiAl("Duyuru no: ", duyuruNo) &&
                    metinSatirAl("Duyuru metni: ", metin)) {
                    duyuruEkle(duyurular, duyuruNo, metin);
                }
                break;
            case 10:
                duyuruTamTur(duyurular);
                break;
            case 11:
                katalogDosyayaYaz(kitaplar, "katalog.txt");
                break;
            case 12:
                katalogDosyadanOkuYazdir("katalog.txt");
                break;
            default:
                cout << "Gecersiz secim, tekrar deneyin.\n";
                break;
        }
    }
}
