#include "modul2.h"

#include <iostream>

using namespace std;

// Yardimci giris ve bosluk kontrol fonksiyonlari

static bool metinBosDegilMi(const string& metin) {
    for (size_t i = 0; i < metin.size(); i++) {
        if (metin[i] != ' ' && metin[i] != '\t' && metin[i] != '\r' && metin[i] != '\n') {
            return true;
        }
    }
    return false;
}

static bool bosOlmayanSatirAl(const string& mesaj, string& sonuc) {
    cout << mesaj;
    if (!getline(cin, sonuc)) {
        return false;
    }
    if (!metinBosDegilMi(sonuc)) {
        cout << "Hata: Bu alan bos birakilamaz.\n";
        return false;
    }
    return true;
}

// Bagli liste tabanli yigin (Stack - LIFO) islemleri

void yiginBaslat(IslemYigini& y) {
    y.top = NULL;
    y.adet = 0;
}

bool yiginBosMu(const IslemYigini& y) {
    return y.top == NULL;
}

// Yiginin tepesine yeni bir islem kaydi ekler (O(1))
bool yiginPush(IslemYigini& y, const string& aciklama) {
    if (!metinBosDegilMi(aciklama)) {
        cout << "Hata: Islem aciklamasi bos olamaz.\n";
        return false;
    }

    IslemDugumu* yeni = new IslemDugumu;
    yeni->aciklama = aciklama;
    yeni->next = y.top;
    y.top = yeni;
    y.adet++;
    return true;
}

// En ustteki kaydi cikarir ve dinamik bellegi delete ile serbest birakir (O(1))
bool yiginPop(IslemYigini& y, string& cikanAciklama) {
    if (yiginBosMu(y)) {
        return false;
    }

    IslemDugumu* silinecek = y.top;
    cikanAciklama = y.top->aciklama;
    y.top = y.top->next;
    delete silinecek;
    y.adet--;
    return true;
}

// En ustteki kaydi cikarmadan gosterir (O(1))
bool yiginPeek(const IslemYigini& y, string& ustAciklama) {
    if (yiginBosMu(y)) {
        return false;
    }

    ustAciklama = y.top->aciklama;
    return true;
}

// Yigindaki tum kayitlari ustten alta (LIFO) listeler (O(n))
void yiginListele(const IslemYigini& y) {
    if (yiginBosMu(y)) {
        cout << "Islem gecmisi yigini bos.\n";
        return;
    }

    cout << "\n--- ISLEM GECMISI (STACK - LIFO) ---\n";
    int sira = 1;
    for (IslemDugumu* p = y.top; p != NULL; p = p->next) {
        cout << sira << ". " << p->aciklama << "\n";
        sira++;
    }
}

// Yigindaki tum dugumleri delete ederek bellegi temizler (O(n))
void yiginTemizle(IslemYigini& y) {
    while (y.top != NULL) {
        IslemDugumu* silinecek = y.top;
        y.top = y.top->next;
        delete silinecek;
    }
    y.adet = 0;
}

// Bagli liste tabanli kuyruk (Queue - FIFO) islemleri

void kuyrukBaslat(OduncKuyrugu& k) {
    k.front = NULL;
    k.rear = NULL;
    k.adet = 0;
}

bool kuyrukBosMu(const OduncKuyrugu& k) {
    return k.front == NULL;
}

// Kuyrugun sonuna yeni ogrenci kaydi ekler (O(1))
bool kuyrukEnqueue(OduncKuyrugu& k,
                   const string& ogrenciNo,
                   const string& adSoyad,
                   const string& talepEdilenKitap) {
    if (!metinBosDegilMi(ogrenciNo) ||
        !metinBosDegilMi(adSoyad) ||
        !metinBosDegilMi(talepEdilenKitap)) {
        cout << "Hata: Ogrenci no, ad-soyad ve kitap bilgisi bos olamaz.\n";
        return false;
    }

    OgrenciDugumu* yeni = new OgrenciDugumu;
    yeni->ogrenciNo = ogrenciNo;
    yeni->adSoyad = adSoyad;
    yeni->talepEdilenKitap = talepEdilenKitap;
    yeni->next = NULL;

    if (kuyrukBosMu(k)) {
        k.front = k.rear = yeni;
    } else {
        k.rear->next = yeni;
        k.rear = yeni;
    }
    k.adet++;
    return true;
}

// Kuyrugun basindaki ilk ogrenciye hizmet verir ve kaydi cikarir (O(1))
bool kuyrukDequeue(OduncKuyrugu& k,
                   string& ogrenciNo,
                   string& adSoyad,
                   string& talepEdilenKitap) {
    if (kuyrukBosMu(k)) {
        return false;
    }

    OgrenciDugumu* silinecek = k.front;
    ogrenciNo = k.front->ogrenciNo;
    adSoyad = k.front->adSoyad;
    talepEdilenKitap = k.front->talepEdilenKitap;

    k.front = k.front->next;
    // Son eleman cikarildiginda rear da NULL yapilmalidir
    if (k.front == NULL) {
        k.rear = NULL;
    }

    delete silinecek;
    k.adet--;
    return true;
}

// Bekleyen ogrenci kuyrugunu FIFO sirasiyla listeler (O(n))
void kuyrukListele(const OduncKuyrugu& k) {
    if (kuyrukBosMu(k)) {
        cout << "Odunc bekleyen ogrenci kuyrugu bos.\n";
        return;
    }

    cout << "\n--- BEKLEYEN OGRENCI KUYRUGU (FIFO) ---\n";
    int sira = 1;
    for (OgrenciDugumu* p = k.front; p != NULL; p = p->next) {
        cout << sira << ". Ogrenci No: " << p->ogrenciNo
             << " | Ad Soyad: " << p->adSoyad
             << " | Kitap: " << p->talepEdilenKitap << "\n";
        sira++;
    }
}

// Kuyruktaki tum dugumleri delete ederek bellegi temizler (O(n))
void kuyrukTemizle(OduncKuyrugu& k) {
    while (k.front != NULL) {
        OgrenciDugumu* silinecek = k.front;
        k.front = k.front->next;
        delete silinecek;
    }
    k.rear = NULL;
    k.adet = 0;
}

// Modul 2 alt menusu

void modul2Menu(OduncKuyrugu& kuyruk, IslemYigini& yigin) {
    int secim = -1;
    while (true) {
        cout << "\n--- [MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)] ---\n"
             << "1. Odunc Sirasina Ogrenci Ekle (Queue - Enqueue)\n"
             << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue - Dequeue)\n"
             << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)\n"
             << "4. Islem Gecmisini Goruntule (Stack - LIFO)\n"
             << "5. En Son Yapilan Islemi Gor (Stack - Peek/Top)\n"
             << "6. Son Islemi Geri Al / Yigindan Cikar (Stack - Pop/Undo)\n"
             << "7. Yigina Manuel Islem Ekle (Stack - Push)\n"
             << "0. Ana Menuye Don\n"
             << "Secim: ";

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

        switch (secim) {
            case 1: {
                string no, ad, kitap;
                if (bosOlmayanSatirAl("Ogrenci No: ", no) &&
                    bosOlmayanSatirAl("Ad Soyad: ", ad) &&
                    bosOlmayanSatirAl("Talep Edilen Kitap: ", kitap)) {
                    if (kuyrukEnqueue(kuyruk, no, ad, kitap)) {
                        yiginPush(yigin, "Queue Enqueue: " + ad + " (" + no + ") - " + kitap);
                        cout << "Ogrenci odunc sirasina eklendi.\n";
                    }
                }
                break;
            }
            case 2: {
                string no, ad, kitap;
                if (kuyrukDequeue(kuyruk, no, ad, kitap)) {
                    cout << "Hizmet verildi: " << ad << " (" << no
                         << ") -> Kitap: " << kitap << "\n";
                    yiginPush(yigin, "Queue Dequeue: " + ad + " (" + no + ") - " + kitap);
                } else {
                    cout << "Kuyruk bos, hizmet verilecek ogrenci yok.\n";
                }
                break;
            }
            case 3:
                kuyrukListele(kuyruk);
                break;
            case 4:
                yiginListele(yigin);
                break;
            case 5: {
                string sonIslem;
                if (yiginPeek(yigin, sonIslem)) {
                    cout << "En son yapilan islem (Peek/Top): " << sonIslem << "\n";
                } else {
                    cout << "Yigin bos, gosterilecek islem yok.\n";
                }
                break;
            }
            case 6: {
                string cikan;
                if (yiginPop(yigin, cikan)) {
                    cout << "Yigindan cikarilan islem (Pop/Undo): " << cikan << "\n";
                } else {
                    cout << "Yigin bos, cikarilacak islem yok.\n";
                }
                break;
            }
            case 7: {
                string aciklama;
                if (bosOlmayanSatirAl("Islem Aciklamasi: ", aciklama)) {
                    if (yiginPush(yigin, aciklama)) {
                        cout << "Islem gecmisine eklendi.\n";
                    }
                }
                break;
            }
            default:
                cout << "Gecersiz secim, tekrar deneyin.\n";
                break;
        }
    }
}
