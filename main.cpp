#ifdef _MSC_VER
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

#include "modul1.h"
#include <iostream>

using namespace std;

static void anaMenu(KitapListesi& kitaplar, DuyuruListesi& duyurular) {
    int secim = -1;
    while (true) {
        cout << "\n=== KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI ===\n"
             << "1. Modul 1: Kitap Katalogu ve Duyurular\n"
             << "2. Modul 2: Islem Gecmisi ve Bekleme Kuyrugu (yakinda)\n"
             << "3. Modul 3: Siralama ve Ikili Arama (yakinda)\n"
             << "4. Modul 4: Kampus Rota Analizi (yakinda)\n"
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
            case 3:
            case 4:
                cout << "Bu modul henuz entegre edilmedi.\n";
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
    listeBaslat(kitaplar);
    duyuruBaslat(duyurular);

    anaMenu(kitaplar, duyurular);

    listeyiTemizle(kitaplar);
    duyuruTemizle(duyurular);

#ifdef _MSC_VER
    _CrtDumpMemoryLeaks();
#endif
    return 0;
}
