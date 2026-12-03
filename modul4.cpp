#include "modul4.h"

#include <iomanip>
#include <iostream>

using namespace std;

// Kullanicidan tam sayi alir; girdi hataliysa tamponu temizleyip tekrar ister
static bool tamSayiOku(const string& mesaj, int& deger) {
    while (true) {
        cout << mesaj;
        if (cin >> deger) {
            cin.ignore(10000, '\n');
            return true;
        }
        if (cin.eof()) {
            return false;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Gecersiz sayi girisi.\n";
    }
}

// DFS gezinmesini ozyinelemeli olarak yuruten yardimci fonksiyon
static void dfsYardimci(const KampusGraf& graf,
                        int dugum,
                        bool ziyaretEdildi[],
                        int ziyaretSirasi[],
                        int& siraSayaci) {
    ziyaretEdildi[dugum] = true;
    ziyaretSirasi[siraSayaci] = dugum;
    siraSayaci++;

    for (int komsu = 0; komsu < graf.binaSayisi; komsu++) {
        if (graf.komsulukMatrisi[dugum][komsu] > 0 && !ziyaretEdildi[komsu]) {
            dfsYardimci(graf, komsu, ziyaretEdildi, ziyaretSirasi, siraSayaci);
        }
    }
}

void grafSifirla(KampusGraf& graf) {
    graf.binaSayisi = 0;
    for (int i = 0; i < MAKS_BINA; i++) {
        graf.binaAdlari[i] = "";
        for (int j = 0; j < MAKS_BINA; j++) {
            graf.komsulukMatrisi[i][j] = 0;
        }
    }
}

bool grafKenarEkle(KampusGraf& graf, int kaynak, int hedef, int mesafe) {
    if (grafBosMu(graf)) {
        return false;
    }
    if (kaynak < 0 || kaynak >= graf.binaSayisi ||
        hedef < 0 || hedef >= graf.binaSayisi) {
        return false;
    }
    if (kaynak == hedef || mesafe <= 0) {
        return false;
    }

    // Yonsuz graf oldugu icin matrisin iki yonune de ayni agirlik yazilir
    graf.komsulukMatrisi[kaynak][hedef] = mesafe;
    graf.komsulukMatrisi[hedef][kaynak] = mesafe;
    return true;
}

void ornekKampusVerisiYukle(KampusGraf& graf) {
    grafSifirla(graf);

    graf.binaSayisi = 6;
    graf.binaAdlari[0] = "Merkez Kutuphane";
    graf.binaAdlari[1] = "MYO Bilgisayar Laboratuvari";
    graf.binaAdlari[2] = "Muhendislik Binasi";
    graf.binaAdlari[3] = "Ogrenci Isleri";
    graf.binaAdlari[4] = "Yemekhane ve Sosyal Alan";
    graf.binaAdlari[5] = "Konferans Salonu";

    grafKenarEkle(graf, 0, 1, 120);
    grafKenarEkle(graf, 0, 3, 150);
    grafKenarEkle(graf, 0, 4, 300);
    grafKenarEkle(graf, 1, 2, 180);
    grafKenarEkle(graf, 1, 4, 220);
    grafKenarEkle(graf, 2, 5, 140);
    grafKenarEkle(graf, 3, 4, 100);
    grafKenarEkle(graf, 4, 5, 210);
}

bool grafBosMu(const KampusGraf& graf) {
    return graf.binaSayisi <= 0 || graf.binaSayisi > MAKS_BINA;
}

void binaListesiniYazdir(const KampusGraf& graf) {
    if (grafBosMu(graf)) {
        cout << "Kampus graf verisi bos.\n";
        return;
    }

    cout << "\n--- KAMPUS BINALARI ---\n";
    for (int i = 0; i < graf.binaSayisi; i++) {
        cout << (i + 1) << ". " << graf.binaAdlari[i] << "\n";
    }
}

void komsulukMatrisiniYazdir(const KampusGraf& graf) {
    if (grafBosMu(graf)) {
        cout << "Kampus graf verisi bos.\n";
        return;
    }

    binaListesiniYazdir(graf);

    cout << "\n--- KOMSULUK MATRISI (METRE) ---\n";
    cout << "Not: 0 degeri dogrudan baglanti olmadigini gosterir.\n\n";

    cout << setw(6) << " ";
    for (int j = 0; j < graf.binaSayisi; j++) {
        cout << setw(7) << ("B" + to_string(j + 1));
    }
    cout << "\n";

    cout << setw(6) << " ";
    for (int j = 0; j < graf.binaSayisi; j++) {
        cout << "-------";
    }
    cout << "\n";

    for (int i = 0; i < graf.binaSayisi; i++) {
        cout << setw(4) << ("B" + to_string(i + 1)) << " |";
        for (int j = 0; j < graf.binaSayisi; j++) {
            cout << setw(7) << graf.komsulukMatrisi[i][j];
        }
        cout << "  (" << graf.binaAdlari[i] << ")\n";
    }
}

// Genislik Oncelikli Arama (BFS) - O(V^2)
void grafBFS(const KampusGraf& graf, int baslangicIndis) {
    if (grafBosMu(graf)) {
        cout << "Kampus graf verisi bos.\n";
        return;
    }
    if (baslangicIndis < 0 || baslangicIndis >= graf.binaSayisi) {
        cout << "Gecersiz baslangic bina numarasi.\n";
        return;
    }

    bool ziyaretEdildi[MAKS_BINA];
    for (int i = 0; i < graf.binaSayisi; i++) {
        ziyaretEdildi[i] = false;
    }

    int kuyruk[MAKS_BINA];
    int on = 0;
    int arka = 0;

    ziyaretEdildi[baslangicIndis] = true;
    kuyruk[arka++] = baslangicIndis;

    cout << "\n--- BFS (GENISLIK ONCELIKLI ARAMA) ---\n";
    cout << "Baslangic: [" << (baslangicIndis + 1) << "] "
         << graf.binaAdlari[baslangicIndis] << "\n";
    cout << "Gezinme Sirasi: ";

    int gezinilenSayisi = 0;
    while (on < arka) {
        int mevcut = kuyruk[on++];
        if (gezinilenSayisi > 0) {
            cout << " -> ";
        }
        cout << "[" << (mevcut + 1) << "] " << graf.binaAdlari[mevcut];
        gezinilenSayisi++;

        for (int komsu = 0; komsu < graf.binaSayisi; komsu++) {
            if (graf.komsulukMatrisi[mevcut][komsu] > 0 && !ziyaretEdildi[komsu]) {
                ziyaretEdildi[komsu] = true;
                kuyruk[arka++] = komsu;
            }
        }
    }
    cout << "\nUlasilan toplam bina sayisi: " << gezinilenSayisi
         << " / " << graf.binaSayisi << "\n";
}

// Derinlik Oncelikli Arama (DFS) - O(V^2)
void grafDFS(const KampusGraf& graf, int baslangicIndis) {
    if (grafBosMu(graf)) {
        cout << "Kampus graf verisi bos.\n";
        return;
    }
    if (baslangicIndis < 0 || baslangicIndis >= graf.binaSayisi) {
        cout << "Gecersiz baslangic bina numarasi.\n";
        return;
    }

    bool ziyaretEdildi[MAKS_BINA];
    int ziyaretSirasi[MAKS_BINA];
    int siraSayaci = 0;

    for (int i = 0; i < graf.binaSayisi; i++) {
        ziyaretEdildi[i] = false;
        ziyaretSirasi[i] = -1;
    }

    dfsYardimci(graf, baslangicIndis, ziyaretEdildi, ziyaretSirasi, siraSayaci);

    cout << "\n--- DFS (DERINLIK ONCELIKLI ARAMA) ---\n";
    cout << "Baslangic: [" << (baslangicIndis + 1) << "] "
         << graf.binaAdlari[baslangicIndis] << "\n";
    cout << "Gezinme Sirasi: ";

    for (int i = 0; i < siraSayaci; i++) {
        if (i > 0) {
            cout << " -> ";
        }
        int dugum = ziyaretSirasi[i];
        cout << "[" << (dugum + 1) << "] " << graf.binaAdlari[dugum];
    }
    cout << "\nUlasilan toplam bina sayisi: " << siraSayaci
         << " / " << graf.binaSayisi << "\n";
}

// Dijkstra En Kisa Yol Algoritmasi - O(V^2)
void dijkstraEnKisaRota(const KampusGraf& graf, int baslangicIndis, int hedefIndis) {
    if (grafBosMu(graf)) {
        cout << "Kampus graf verisi bos.\n";
        return;
    }
    if (baslangicIndis < 0 || baslangicIndis >= graf.binaSayisi ||
        hedefIndis < 0 || hedefIndis >= graf.binaSayisi) {
        cout << "Gecersiz baslangic veya hedef bina numarasi.\n";
        return;
    }

    cout << "\n--- DIJKSTRA EN KISA ROTA ---\n";
    cout << "Baslangic: [" << (baslangicIndis + 1) << "] "
         << graf.binaAdlari[baslangicIndis] << "\n";
    cout << "Hedef    : [" << (hedefIndis + 1) << "] "
         << graf.binaAdlari[hedefIndis] << "\n";

    if (baslangicIndis == hedefIndis) {
        cout << "Baslangic ve hedef bina ayni. Toplam mesafe: 0 metre.\n";
        return;
    }

    int mesafe[MAKS_BINA];
    bool ziyaretEdildi[MAKS_BINA];
    int onceki[MAKS_BINA];

    for (int i = 0; i < graf.binaSayisi; i++) {
        mesafe[i] = SONSUZ_MESAFE;
        ziyaretEdildi[i] = false;
        onceki[i] = -1;
    }

    mesafe[baslangicIndis] = 0;

    for (int adim = 0; adim < graf.binaSayisi; adim++) {
        int enKisaDugum = -1;
        int enKisaMesafe = SONSUZ_MESAFE;

        for (int i = 0; i < graf.binaSayisi; i++) {
            if (!ziyaretEdildi[i] && mesafe[i] < enKisaMesafe) {
                enKisaMesafe = mesafe[i];
                enKisaDugum = i;
            }
        }

        if (enKisaDugum == -1) {
            break;
        }

        ziyaretEdildi[enKisaDugum] = true;

        for (int komsu = 0; komsu < graf.binaSayisi; komsu++) {
            int kenarAgirligi = graf.komsulukMatrisi[enKisaDugum][komsu];
            if (kenarAgirligi > 0 && !ziyaretEdildi[komsu] &&
                mesafe[enKisaDugum] != SONSUZ_MESAFE) {
                int yeniMesafe = mesafe[enKisaDugum] + kenarAgirligi;
                if (yeniMesafe < mesafe[komsu]) {
                    mesafe[komsu] = yeniMesafe;
                    onceki[komsu] = enKisaDugum;
                }
            }
        }
    }

    if (mesafe[hedefIndis] == SONSUZ_MESAFE) {
        cout << "Secilen binalar arasinda ulasilabilir bir rota bulunamadi.\n";
        return;
    }

    // onceki[] dizisinden hedef -> baslangic rotasini toplayip tersten yazdir
    int rota[MAKS_BINA];
    int rotaUzunlugu = 0;
    for (int v = hedefIndis; v != -1; v = onceki[v]) {
        rota[rotaUzunlugu++] = v;
    }

    cout << "Izlenen Rota: ";
    for (int i = rotaUzunlugu - 1; i >= 0; i--) {
        int dugum = rota[i];
        cout << "[" << (dugum + 1) << "] " << graf.binaAdlari[dugum];
        if (i > 0) {
            int sonrakiDugum = rota[i - 1];
            int adimMesafe = graf.komsulukMatrisi[dugum][sonrakiDugum];
            cout << " --(" << adimMesafe << " m)--> ";
        }
    }
    cout << "\nToplam En Kisa Mesafe: " << mesafe[hedefIndis] << " metre\n";
}

void modul4Menu(KampusGraf& graf) {
    int secim = -1;

    while (true) {
        cout << "\n--- [MODUL 4: GRAF VE KAMPUS ROTA ANALIZI] ---\n"
             << "1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)\n"
             << "2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi\n"
             << "3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi\n"
             << "4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)\n"
             << "0. Ana Menuye Don\n";

        if (!tamSayiOku("Secim: ", secim)) {
            break;
        }

        if (secim == 0) {
            break;
        }

        switch (secim) {
            case 1:
                komsulukMatrisiniYazdir(graf);
                break;

            case 2: {
                if (grafBosMu(graf)) {
                    cout << "Kampus graf verisi bos.\n";
                    break;
                }
                binaListesiniYazdir(graf);
                int baslangic = 0;
                if (!tamSayiOku("BFS baslangic bina numarasi (1-" +
                                to_string(graf.binaSayisi) + "): ", baslangic)) {
                    return;
                }
                grafBFS(graf, baslangic - 1);
                break;
            }

            case 3: {
                if (grafBosMu(graf)) {
                    cout << "Kampus graf verisi bos.\n";
                    break;
                }
                binaListesiniYazdir(graf);
                int baslangic = 0;
                if (!tamSayiOku("DFS baslangic bina numarasi (1-" +
                                to_string(graf.binaSayisi) + "): ", baslangic)) {
                    return;
                }
                grafDFS(graf, baslangic - 1);
                break;
            }

            case 4: {
                if (grafBosMu(graf)) {
                    cout << "Kampus graf verisi bos.\n";
                    break;
                }
                binaListesiniYazdir(graf);
                int baslangic = 0;
                if (!tamSayiOku("Baslangic bina numarasi (1-" +
                                to_string(graf.binaSayisi) + "): ", baslangic)) {
                    return;
                }
                if (baslangic < 1 || baslangic > graf.binaSayisi) {
                    cout << "Gecersiz baslangic bina numarasi.\n";
                    break;
                }
                int hedef = 0;
                if (!tamSayiOku("Hedef bina numarasi (1-" +
                                to_string(graf.binaSayisi) + "): ", hedef)) {
                    return;
                }
                if (hedef < 1 || hedef > graf.binaSayisi) {
                    cout << "Gecersiz hedef bina numarasi.\n";
                    break;
                }
                dijkstraEnKisaRota(graf, baslangic - 1, hedef - 1);
                break;
            }

            default:
                cout << "Gecersiz secim, tekrar deneyin.\n";
                break;
        }
    }
}
