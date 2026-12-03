#include "../modul1.h"
#include "../modul3.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// Test sirasinda std::cout ciktisini yakalamak icin RAII yardimcisi
struct CoutCapture {
    std::ostringstream oss;
    std::streambuf* oldBuf;
    CoutCapture() : oldBuf(std::cout.rdbuf(oss.rdbuf())) {}
    ~CoutCapture() { std::cout.rdbuf(oldBuf); }
    std::string str() const { return oss.str(); }
};

// Test sirasinda std::cin girdisini simule etmek icin RAII yardimcisi
struct CinFeed {
    std::istringstream iss;
    std::streambuf* oldBuf;
    explicit CinFeed(const std::string& input)
        : iss(input), oldBuf(std::cin.rdbuf(iss.rdbuf())) {}
    ~CinFeed() { std::cin.rdbuf(oldBuf); }
};

static void testBosListeVeBosDizi() {
    KitapListesi kitaplar;
    listeBaslat(kitaplar);

    int kars = -1, takas = -1, kaydirma = -1, adim = -1;
    bubbleSortSayfa(NULL, 0, kars, takas);
    assert(kars == 0 && takas == 0);

    insertionSortSayfa(NULL, 0, kars, kaydirma);
    assert(kars == 0 && kaydirma == 0);

    quickSortId(NULL, 0, -1, kars, takas);
    assert(kars == 0 && takas == 0);

    assert(binarySearchId(NULL, 0, 101, adim) == -1);
    assert(adim == 0);

    std::string out;
    {
        CoutCapture cap;
        CinFeed feed("1\n2\n0\n");
        modul3Menu(kitaplar);
        out = cap.str();
    }
    assert(out.find("Katalog bos") != std::string::npos);

    std::cout << "[PASS] testBosListeVeBosDizi\n";
}

static void testTekEleman() {
    Kitap tek[1];
    tek[0].id = 105;
    tek[0].ad = "Tek Kitap";
    tek[0].yazar = "Yazar";
    tek[0].sayfa = 250;
    tek[0].next = NULL;
    tek[0].prev = NULL;

    int kars = -1, takas = -1, kaydirma = -1, adim = 0;
    bubbleSortSayfa(tek, 1, kars, takas);
    assert(kars == 0 && takas == 0 && tek[0].id == 105);

    insertionSortSayfa(tek, 1, kars, kaydirma);
    assert(kars == 0 && kaydirma == 0 && tek[0].id == 105);

    quickSortId(tek, 0, 0, kars, takas);
    assert(kars == 0 && takas == 0 && tek[0].id == 105);

    assert(binarySearchId(tek, 1, 105, adim) == 0 && adim == 1);
    assert(binarySearchId(tek, 1, 999, adim) == -1 && adim == 1);

    std::cout << "[PASS] testTekEleman\n";
}

static void testBubbleVeInsertionSayfaSirasi() {
    KitapListesi kitaplar;
    listeBaslat(kitaplar);
    // Sayfalar: 350, 420, 510, 280, 600 (karisik sira)
    kitapSonaEkle(kitaplar, 103, "Algoritma", "Y1", 510);
    kitapSonaEkle(kitaplar, 101, "Veri Yapilari", "Y2", 350);
    kitapSonaEkle(kitaplar, 105, "Isletim", "Y3", 600);
    kitapSonaEkle(kitaplar, 104, "Veritabani", "Y4", 280);
    kitapSonaEkle(kitaplar, 102, "C++", "Y5", 420);

    Kitap diziBubble[5];
    Kitap diziInsertion[5];
    int n1 = listedenDiziyeAktar(kitaplar, diziBubble, 5);
    int n2 = listedenDiziyeAktar(kitaplar, diziInsertion, 5);
    assert(n1 == 5 && n2 == 5);

    int bKars = 0, bTakas = 0;
    bubbleSortSayfa(diziBubble, n1, bKars, bTakas);
    assert(bKars > 0 && bTakas > 0);

    int iKars = 0, iKaydirma = 0;
    insertionSortSayfa(diziInsertion, n2, iKars, iKaydirma);
    assert(iKars > 0 && iKaydirma > 0);

    int beklenenSayfalar[5] = {280, 350, 420, 510, 600};
    for (int i = 0; i < 5; i++) {
        assert(diziBubble[i].sayfa == beklenenSayfalar[i]);
        assert(diziInsertion[i].sayfa == beklenenSayfalar[i]);
    }

    // Zaten sirali dizide takas ve kaydirma 0 olmali
    bubbleSortSayfa(diziBubble, n1, bKars, bTakas);
    assert(bKars == 4 && bTakas == 0);
    insertionSortSayfa(diziInsertion, n2, iKars, iKaydirma);
    assert(iKars == 4 && iKaydirma == 0);

    // Orijinal bagli liste sirasi bozulmamis olmali
    assert(kitaplar.bas->id == 103 && kitaplar.son->id == 102);

    listeyiTemizle(kitaplar);
    std::cout << "[PASS] testBubbleVeInsertionSayfaSirasi\n";
}

static void testQuickSortVeBinarySearchId() {
    KitapListesi kitaplar;
    listeBaslat(kitaplar);
    kitapSonaEkle(kitaplar, 105, "Kitap E", "Y5", 600);
    kitapSonaEkle(kitaplar, 101, "Kitap A", "Y1", 350);
    kitapSonaEkle(kitaplar, 104, "Kitap D", "Y4", 280);
    kitapSonaEkle(kitaplar, 102, "Kitap B", "Y2", 420);
    kitapSonaEkle(kitaplar, 103, "Kitap C", "Y3", 510);

    Kitap dizi[5];
    int n = listedenDiziyeAktar(kitaplar, dizi, 5);
    assert(n == 5);

    int qKars = 0, qTakas = 0;
    quickSortId(dizi, 0, n - 1, qKars, qTakas);
    assert(qKars > 0 && qTakas > 0);

    for (int i = 0; i < n; i++) {
        assert(dizi[i].id == 101 + i);
    }

    // Bulunan ID testleri (ilk, orta, son)
    int adim = 0;
    assert(binarySearchId(dizi, n, 101, adim) == 0 && adim >= 1);
    assert(binarySearchId(dizi, n, 103, adim) == 2 && adim == 1);
    assert(binarySearchId(dizi, n, 105, adim) == 4 && adim >= 1);

    // Bulunamayan ID testleri (arada, kucuk, buyuk)
    assert(binarySearchId(dizi, n, 100, adim) == -1 && adim >= 1);
    assert(binarySearchId(dizi, n, 999, adim) == -1 && adim >= 1);

    listeyiTemizle(kitaplar);
    std::cout << "[PASS] testQuickSortVeBinarySearchId\n";
}

static void testMenuAkisiVeGecersizGiris() {
    KitapListesi kitaplar;
    listeBaslat(kitaplar);
    kitapSonaEkle(kitaplar, 101, "Veri Yapilari", "Ali Yilmaz", 350);
    kitapSonaEkle(kitaplar, 102, "C++ Programlama", "Ayse Kaya", 420);
    kitapSonaEkle(kitaplar, 103, "Algoritma Analizi", "Mehmet Demir", 510);
    kitapSonaEkle(kitaplar, 104, "Veritabani Sistemleri", "Zeynep Arslan", 280);
    kitapSonaEkle(kitaplar, 105, "Isletim Sistemleri", "Can Ozturk", 600);

    // Gecersiz secim, secenek 1, secenek 2 (bulunan ID 104), secenek 2 (bulunamayan ID 999),
    // secenek 2 (gecersiz ID abc), secenek 2 (negatif ID -5), cikis 0
    std::string girdi =
        "abc\n"
        "99\n"
        "1\n"
        "2\n104\n"
        "2\n999\n"
        "2\nabc\n"
        "2\n-5\n"
        "0\n";

    std::string out;
    {
        CoutCapture cap;
        CinFeed feed(girdi);
        modul3Menu(kitaplar);
        out = cap.str();
    }

    assert(out.find("Gecersiz secim") != std::string::npos);
    assert(out.find("Bubble Sort") != std::string::npos);
    assert(out.find("Insertion Sort") != std::string::npos);
    assert(out.find("Quick Sort") != std::string::npos);
    assert(out.find("Kitap bulundu") != std::string::npos);
    assert(out.find("Veritabani Sistemleri") != std::string::npos);
    assert(out.find("bulunamadi") != std::string::npos);
    assert(out.find("Gecersiz sayi girisi") != std::string::npos);
    assert(out.find("Deger pozitif olmalidir") != std::string::npos);

    listeyiTemizle(kitaplar);
    std::cout << "[PASS] testMenuAkisiVeGecersizGiris\n";
}

int main() {
    testBosListeVeBosDizi();
    testTekEleman();
    testBubbleVeInsertionSayfaSirasi();
    testQuickSortVeBinarySearchId();
    testMenuAkisiVeGecersizGiris();
    std::cout << "\nTum Modul 3 testleri basariyla gecti.\n";
    return 0;
}
