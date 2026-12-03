#ifdef _MSC_VER
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

#include "modul1.h"
#include "modul2.h"
#include "modul3.h"
#include "modul4.h"
#include <iostream>

using namespace std;

static void anaMenu(KitapListesi& kitaplar,
                    DuyuruListesi& duyurular,
                    OduncKuyrugu& kuyruk,
                    IslemYigini& yigin,
                    KampusGraf& kampusGraf) {
    int secim = -1;
    while (true) {
        cout << "\n=== KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI ===\n"
             << "1. Modul 1: Kitap Katalogu ve Duyurular\n"
             << "2. Modul 2: Islem Gecmisi ve Bekleme Kuyrugu\n"
             << "3. Modul 3: Siralama ve Ikili Arama\n"
             << "4. Modul 4: Kampus Rota Analizi\n"
             << "0. Cikis\n"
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
            case 1:
                modul1Menu(kitaplar, duyurular);
                break;
            case 2:
                modul2Menu(kuyruk, yigin);
                break;
            case 3:
                modul3Menu(kitaplar);
                break;
            case 4:
                modul4Menu(kampusGraf);
                break;
            default:
                cout << "Gecersiz secim, tekrar deneyin.\n";
                break;
        }
    }
}

int main() {
    KitapListesi kitaplar;
    DuyuruListesi duyurular;
    OduncKuyrugu kuyruk;
    IslemYigini yigin;
    KampusGraf kampusGraf;

    listeBaslat(kitaplar);
    duyuruBaslat(duyurular);
    kuyrukBaslat(kuyruk);
    yiginBaslat(yigin);

    ornekVeriYukle(kitaplar, duyurular);
    ornekKampusVerisiYukle(kampusGraf);

    anaMenu(kitaplar, duyurular, kuyruk, yigin, kampusGraf);

    listeyiTemizle(kitaplar);
    duyuruTemizle(duyurular);
    kuyrukTemizle(kuyruk);
    yiginTemizle(yigin);

#ifdef _MSC_VER
    _CrtDumpMemoryLeaks();
#endif
    return 0;
}
