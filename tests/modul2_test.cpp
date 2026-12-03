#include "../modul2.h"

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

static void testBosYiginVeBosKuyruk() {
    IslemYigini y;
    OduncKuyrugu k;
    yiginBaslat(y);
    kuyrukBaslat(k);

    assert(yiginBosMu(y) && y.top == NULL && y.adet == 0);
    assert(kuyrukBosMu(k) && k.front == NULL && k.rear == NULL && k.adet == 0);

    std::string metin, no, ad, kitap;
    assert(!yiginPeek(y, metin));
    assert(!yiginPop(y, metin));
    assert(!kuyrukDequeue(k, no, ad, kitap));

    {
        CoutCapture cap;
        yiginListele(y);
        kuyrukListele(k);
        assert(cap.str().find("bos") != std::string::npos);
    }

    std::cout << "[PASS] testBosYiginVeBosKuyruk\n";
}

static void testBosGirdiReddi() {
    IslemYigini y;
    OduncKuyrugu k;
    yiginBaslat(y);
    kuyrukBaslat(k);

    {
        CoutCapture cap;
        assert(!yiginPush(y, ""));
        assert(!yiginPush(y, "   "));
        assert(!kuyrukEnqueue(k, "", "Ali", "Kitap"));
        assert(!kuyrukEnqueue(k, "101", " ", "Kitap"));
        assert(!kuyrukEnqueue(k, "101", "Ali", ""));
    }

    assert(yiginBosMu(y) && y.adet == 0);
    assert(kuyrukBosMu(k) && k.adet == 0);

    std::cout << "[PASS] testBosGirdiReddi\n";
}

static void testYiginLifoIslemleri() {
    IslemYigini y;
    yiginBaslat(y);

    assert(yiginPush(y, "Islem 1"));
    assert(yiginPush(y, "Islem 2"));
    assert(yiginPush(y, "Islem 3"));
    assert(y.adet == 3);

    {
        CoutCapture cap;
        yiginListele(y);
        std::string out = cap.str();
        size_t p3 = out.find("Islem 3");
        size_t p2 = out.find("Islem 2");
        size_t p1 = out.find("Islem 1");
        assert(p3 != std::string::npos && p2 != std::string::npos && p1 != std::string::npos);
        assert(p3 < p2 && p2 < p1);
    }

    std::string ust, cikan;
    assert(yiginPeek(y, ust) && ust == "Islem 3");
    assert(y.adet == 3);

    assert(yiginPop(y, cikan) && cikan == "Islem 3");
    assert(yiginPeek(y, ust) && ust == "Islem 2");
    assert(yiginPop(y, cikan) && cikan == "Islem 2");
    assert(yiginPop(y, cikan) && cikan == "Islem 1");
    assert(yiginBosMu(y) && y.adet == 0);
    assert(!yiginPop(y, cikan));

    std::cout << "[PASS] testYiginLifoIslemleri\n";
}

static void testKuyrukFifoVeTekElemanSilme() {
    OduncKuyrugu k;
    kuyrukBaslat(k);

    assert(kuyrukEnqueue(k, "101", "Ahmet Yilmaz", "Veri Yapilari"));
    assert(kuyrukEnqueue(k, "102", "Ayse Demir", "C++ Programlama"));
    assert(kuyrukEnqueue(k, "103", "Mehmet Kaya", "Algoritma Analizi"));
    assert(k.adet == 3);

    {
        CoutCapture cap;
        kuyrukListele(k);
        std::string out = cap.str();
        size_t p1 = out.find("101");
        size_t p2 = out.find("102");
        size_t p3 = out.find("103");
        assert(p1 != std::string::npos && p2 != std::string::npos && p3 != std::string::npos);
        assert(p1 < p2 && p2 < p3);
    }

    std::string no, ad, kitap;
    assert(kuyrukDequeue(k, no, ad, kitap));
    assert(no == "101" && ad == "Ahmet Yilmaz" && kitap == "Veri Yapilari");
    assert(k.adet == 2);

    assert(kuyrukDequeue(k, no, ad, kitap));
    assert(no == "102" && ad == "Ayse Demir" && kitap == "C++ Programlama");
    assert(k.adet == 1);
    assert(k.front == k.rear && k.front != NULL);

    // Son eleman cikarildiginda hem front hem rear NULL olmali
    assert(kuyrukDequeue(k, no, ad, kitap));
    assert(no == "103" && ad == "Mehmet Kaya" && kitap == "Algoritma Analizi");
    assert(kuyrukBosMu(k) && k.front == NULL && k.rear == NULL && k.adet == 0);

    // Bosaldiktan sonra yeniden eklenebilmeli
    assert(kuyrukEnqueue(k, "104", "Zeynep Arslan", "Isletim Sistemleri"));
    assert(k.front != NULL && k.rear == k.front && k.adet == 1);
    assert(kuyrukDequeue(k, no, ad, kitap) && no == "104");
    assert(kuyrukBosMu(k));

    std::cout << "[PASS] testKuyrukFifoVeTekElemanSilme\n";
}

static void testTemizleVeTekrarKullanim() {
    OduncKuyrugu k;
    IslemYigini y;
    kuyrukBaslat(k);
    yiginBaslat(y);

    assert(kuyrukEnqueue(k, "20250101", "Ahmet Yilmaz", "Veri Yapilari"));
    assert(kuyrukEnqueue(k, "20250102", "Ayse Demir", "C++ Programlama"));
    assert(yiginPush(y, "Islem 1"));
    assert(yiginPush(y, "Islem 2"));
    assert(k.adet == 2 && y.adet == 2);

    kuyrukTemizle(k);
    yiginTemizle(y);
    assert(kuyrukBosMu(k) && k.front == NULL && k.rear == NULL && k.adet == 0);
    assert(yiginBosMu(y) && y.top == NULL && y.adet == 0);

    // Temizlik sonrasi tekrar kullanilabilmeli
    assert(kuyrukEnqueue(k, "20250103", "Mehmet Kaya", "Algoritma Analizi"));
    assert(yiginPush(y, "Yeni Islem"));
    assert(k.adet == 1 && y.adet == 1);

    kuyrukTemizle(k);
    yiginTemizle(y);

    std::cout << "[PASS] testTemizleVeTekrarKullanim\n";
}

static void testMenuAkisiVeGecersizGiris() {
    OduncKuyrugu k;
    IslemYigini y;
    kuyrukBaslat(k);
    yiginBaslat(y);

    std::string girdi =
        "abc\n"
        "99\n"
        "1\n20250505\nCaner Aksoy\nVeri Yapilari\n"
        "3\n"
        "2\n"
        "7\nManuel kontrol yapildi\n"
        "5\n"
        "4\n"
        "6\n"
        "0\n";

    std::string out;
    {
        CoutCapture cap;
        CinFeed feed(girdi);
        modul2Menu(k, y);
        out = cap.str();
    }
    assert(out.find("Gecersiz secim") != std::string::npos);
    assert(out.find("Caner Aksoy") != std::string::npos);
    assert(out.find("Manuel kontrol yapildi") != std::string::npos);
    assert(kuyrukBosMu(k));
    assert(y.adet == 2); // Enqueue + Dequeue kayitlari (manuel olan pop edildi)

    kuyrukTemizle(k);
    yiginTemizle(y);

    std::cout << "[PASS] testMenuAkisiVeGecersizGiris\n";
}

int main() {
    testBosYiginVeBosKuyruk();
    testBosGirdiReddi();
    testYiginLifoIslemleri();
    testKuyrukFifoVeTekElemanSilme();
    testTemizleVeTekrarKullanim();
    testMenuAkisiVeGecersizGiris();
    std::cout << "\nTum Modul 2 testleri basariyla gecti.\n";
    return 0;
}
