#include "modul3.h"

#include <iostream>
#include <string>

using namespace std;

// Iki Kitap kaydinin yerini degistirir
static void kitapTakas(Kitap& a, Kitap& b) {
    Kitap gecici = a;
    a = b;
    b = gecici;
}

// Ayni baslangic verisi uzerinde karsilastirma yapabilmek icin diziyi kopyalar
static void diziKopyala(const Kitap kaynak[], Kitap hedef[], int n) {
    for (int i = 0; i < n; i++) {
        hedef[i] = kaynak[i];
    }
}

// Dizi icindeki kitap kayitlarini ekrana yazdirir
static void diziListele(const Kitap dizi[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "ID: " << dizi[i].id
             << " | Ad: " << dizi[i].ad
             << " | Yazar: " << dizi[i].yazar
             << " | Sayfa: " << dizi[i].sayfa << "\n";
    }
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

// Bagli listedeki kitaplari yeni bir dinamik diziye aktarir; liste bossa NULL doner
static Kitap* listedenDinamikDiziOlustur(const KitapListesi& kitaplar, int& n) {
    n = 0;
    if (kitaplar.adet <= 0 || kitaplar.bas == NULL) {
        return NULL;
    }

    Kitap* dizi = new Kitap[kitaplar.adet];
    n = listedenDiziyeAktar(kitaplar, dizi, kitaplar.adet);
    if (n <= 0) {
        delete[] dizi;
        return NULL;
    }
    return dizi;
}

// Bubble Sort: Sayfa sayisina gore kucukten buyuge siralar (O(n^2), en iyi O(n))
void bubbleSortSayfa(Kitap dizi[], int n, int& karsilastirma, int& takas) {
    karsilastirma = 0;
    takas = 0;
    if (dizi == NULL || n <= 1) {
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        bool degisti = false;
        for (int j = 0; j < n - 1 - i; j++) {
            karsilastirma++;
            if (dizi[j].sayfa > dizi[j + 1].sayfa) {
                kitapTakas(dizi[j], dizi[j + 1]);
                takas++;
                degisti = true;
            }
        }
        // Ic dongude hic takas olmadiysa dizi zaten siralidir
        if (!degisti) {
            break;
        }
    }
}

// Insertion Sort: Sayfa sayisina gore kucukten buyuge siralar (O(n^2), en iyi O(n))
void insertionSortSayfa(Kitap dizi[], int n, int& karsilastirma, int& kaydirma) {
    karsilastirma = 0;
    kaydirma = 0;
    if (dizi == NULL || n <= 1) {
        return;
    }

    for (int i = 1; i < n; i++) {
        Kitap anahtar = dizi[i];
        int j = i - 1;

        while (j >= 0) {
            karsilastirma++;
            if (dizi[j].sayfa > anahtar.sayfa) {
                dizi[j + 1] = dizi[j];
                kaydirma++;
                j--;
            } else {
                break;
            }
        }
        dizi[j + 1] = anahtar;
    }
}

// Quick Sort bolumleme (Lomuto): Son elemani pivot secip ID'ye gore ayirir
static int parcalaId(Kitap dizi[], int sol, int sag, int& karsilastirma, int& takas) {
    int pivotId = dizi[sag].id;
    int i = sol - 1;

    for (int j = sol; j < sag; j++) {
        karsilastirma++;
        if (dizi[j].id <= pivotId) {
            i++;
            if (i != j) {
                kitapTakas(dizi[i], dizi[j]);
                takas++;
            }
        }
    }

    if (i + 1 != sag) {
        kitapTakas(dizi[i + 1], dizi[sag]);
        takas++;
    }
    return i + 1;
}

// Quick Sort ozyinelemeli yardimcisi (sayaclari sifirlamadan calisir)
static void quickSortOzyinele(Kitap dizi[], int sol, int sag, int& karsilastirma, int& takas) {
    if (sol >= sag) {
        return;
    }
    int pivotIdx = parcalaId(dizi, sol, sag, karsilastirma, takas);
    quickSortOzyinele(dizi, sol, pivotIdx - 1, karsilastirma, takas);
    quickSortOzyinele(dizi, pivotIdx + 1, sag, karsilastirma, takas);
}

// Quick Sort: Kitaplari ID degerine gore kucukten buyuge siralar (ortalama O(n log n))
void quickSortId(Kitap dizi[], int sol, int sag, int& karsilastirma, int& takas) {
    karsilastirma = 0;
    takas = 0;
    if (dizi == NULL || sol < 0 || sol >= sag) {
        return;
    }
    quickSortOzyinele(dizi, sol, sag, karsilastirma, takas);
}

// Binary Search: ID'ye gore sirali dizide ikili arama yapar (O(log n))
int binarySearchId(const Kitap dizi[], int n, int arananId, int& adimSayisi) {
    adimSayisi = 0;
    if (dizi == NULL || n <= 0) {
        return -1;
    }

    int sol = 0;
    int sag = n - 1;
    while (sol <= sag) {
        adimSayisi++;
        int orta = sol + (sag - sol) / 2;
        if (dizi[orta].id == arananId) {
            return orta;
        }
        if (dizi[orta].id < arananId) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }
    return -1;
}

void modul3Menu(const KitapListesi& kitaplar) {
    int secim = -1;
    while (true) {
        cout << "\n--- [MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI] ---\n"
             << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)\n"
             << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)\n"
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
                int n = 0;
                Kitap* diziBubble = listedenDinamikDiziOlustur(kitaplar, n);
                if (diziBubble == NULL) {
                    cout << "Katalog bos, siralama yapilamadi.\n";
                    break;
                }

                // Iki algoritmayi ayni baslangic dizisi uzerinde karsilastirmak icin kopya al
                Kitap* diziInsertion = new Kitap[n];
                diziKopyala(diziBubble, diziInsertion, n);

                int bKarsilastirma = 0, bTakas = 0;
                int iKarsilastirma = 0, iKaydirma = 0;

                bubbleSortSayfa(diziBubble, n, bKarsilastirma, bTakas);
                insertionSortSayfa(diziInsertion, n, iKarsilastirma, iKaydirma);

                cout << "\n--- SAYFA SAYISINA GORE SIRALAMA KARSILASTIRMASI ---\n"
                     << "Eleman Sayisi  : " << n << "\n"
                     << "Bubble Sort    -> Karsilastirma: " << bKarsilastirma
                     << " | Takas   : " << bTakas << "\n"
                     << "Insertion Sort -> Karsilastirma: " << iKarsilastirma
                     << " | Kaydirma: " << iKaydirma << "\n"
                     << "\n--- SIRALANMIS KITAPLAR (SAYFA SAYISI ARTAN) ---\n";
                diziListele(diziInsertion, n);

                delete[] diziBubble;
                delete[] diziInsertion;
                break;
            }
            case 2: {
                int n = 0;
                Kitap* dizi = listedenDinamikDiziOlustur(kitaplar, n);
                if (dizi == NULL) {
                    cout << "Katalog bos, siralama ve arama yapilamadi.\n";
                    break;
                }

                int qKarsilastirma = 0, qTakas = 0;
                quickSortId(dizi, 0, n - 1, qKarsilastirma, qTakas);

                cout << "\n--- QUICK SORT (ID DEGERINE GORE) ---\n"
                     << "Eleman Sayisi : " << n << "\n"
                     << "Karsilastirma : " << qKarsilastirma
                     << " | Takas: " << qTakas << "\n"
                     << "\n--- ID'YE GORE SIRALANMIS KITAPLAR ---\n";
                diziListele(dizi, n);

                int arananId = 0;
                if (pozitifTamSayiAl("\nAranacak Kitap ID: ", arananId)) {
                    int adimSayisi = 0;
                    int bulunanIdx = binarySearchId(dizi, n, arananId, adimSayisi);
                    if (bulunanIdx != -1) {
                        cout << "Kitap bulundu (Adim sayisi: " << adimSayisi << "):\n"
                             << "ID: " << dizi[bulunanIdx].id
                             << " | Ad: " << dizi[bulunanIdx].ad
                             << " | Yazar: " << dizi[bulunanIdx].yazar
                             << " | Sayfa: " << dizi[bulunanIdx].sayfa << "\n";
                    } else {
                        cout << "ID " << arananId << " ile kitap bulunamadi (Adim sayisi: "
                             << adimSayisi << ").\n";
                    }
                }

                delete[] dizi;
                break;
            }
            default:
                cout << "Gecersiz secim, tekrar deneyin.\n";
                break;
        }
    }
}
