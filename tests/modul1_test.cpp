#include "../modul1.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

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
    explicit CinFeed(const std::string& input) : iss(input), oldBuf(std::cin.rdbuf(iss.rdbuf())) {}
    ~CinFeed() { std::cin.rdbuf(oldBuf); }
};

static void testBasaVeSonaEkle() {
    KitapListesi l;
    listeBaslat(l);
    assert(l.bas == NULL && l.son == NULL && l.adet == 0);

    assert(kitapBasaEkle(l, 101, "Veri Yapilari", "Ali Yilmaz", 350));
    assert(l.bas != NULL && l.son != NULL);
    assert(l.bas->id == 101 && l.son->id == 101 && l.adet == 1);

    assert(kitapSonaEkle(l, 102, "C++ Programlama", "Ayse Kaya", 420));
    assert(l.bas->id == 101 && l.son->id == 102 && l.adet == 2);
    assert(l.bas->next == l.son && l.son->prev == l.bas);

    // T3: basa ekleme mevcut elemanin onune gecmeli
    assert(kitapBasaEkle(l, 100, "Giris", "Veli Can", 150));
    assert(l.bas->id == 100 && l.bas->next->id == 101 && l.adet == 3);
    assert(l.bas->next->prev == l.bas && l.bas->prev == NULL);

    // T8 & T28: tekrar eden ID, <= 0 degerler ve '|' iceren alanlar reddedilmeli
    assert(!kitapBasaEkle(l, 101, "Tekrar", "Yazar", 100));
    assert(!kitapSonaEkle(l, 0, "Gecersiz", "Yazar", 100));
    assert(!kitapSonaEkle(l, -5, "Negatif", "Yazar", 100));
    assert(!kitapSonaEkle(l, 103, "Bozuk|Ad", "Yazar", 100));
    assert(!kitapSonaEkle(l, 103, "Normal", "Bozuk|Yazar", 100));
    assert(!kitapSonaEkle(l, 103, "", "Yazar", 100));
    assert(!kitapSonaEkle(l, 103, "Normal", "Yazar", 0));
    assert(l.adet == 3);

    listeyiTemizle(l);
    assert(l.bas == NULL && l.son == NULL && l.adet == 0);
}

static void testOncesineEkleVeSil() {
    KitapListesi l;
    listeBaslat(l);

    assert(kitapSonaEkle(l, 101, "Kitap 1", "Yazar 1", 100));
    assert(kitapSonaEkle(l, 102, "Kitap 2", "Yazar 2", 200));

    // T5: araya (102 oncesine 103) -> 101, 103, 102
    assert(kitapOncesineEkle(l, 102, 103, "Kitap 3", "Yazar 3", 300));
    assert(l.adet == 3);
    assert(l.bas->id == 101 && l.bas->next->id == 103 && l.son->id == 102);
    assert(l.son->prev->id == 103 && l.bas->next->prev->id == 101);

    // T6: hedef = ilk dugum (101 oncesine 104) -> 104, 101, 103, 102
    assert(kitapOncesineEkle(l, 101, 104, "Kitap 4", "Yazar 4", 400));
    assert(l.bas->id == 104 && l.bas->next->id == 101 && l.adet == 4);
    assert(l.bas->prev == NULL && l.bas->next->prev == l.bas);

    // T7 & T8: olmayan hedef (999) ve var olan yeni ID (102)
    assert(!kitapOncesineEkle(l, 999, 105, "Yok", "Yazar", 100));
    assert(!kitapOncesineEkle(l, 101, 102, "Tekrar", "Yazar", 100));
    assert(l.adet == 4);

    // T10: orta dugumu silme (103) -> 104, 101, 102
    assert(kitapSil(l, 103));
    assert(l.adet == 3 && l.bas->next->id == 101 && l.bas->next->next->id == 102);
    assert(l.son->prev->id == 101);

    // T9: ilk dugumu silme (104) -> 101, 102
    assert(kitapSil(l, 104));
    assert(l.adet == 2 && l.bas->id == 101 && l.bas->prev == NULL);

    // T11: son dugumu silme (102) -> 101
    assert(kitapSil(l, 102));
    assert(l.adet == 1 && l.bas->id == 101 && l.son->id == 101 && l.bas->next == NULL);

    // T12: tek elemanli listede silme (101) -> bos
    assert(kitapSil(l, 101));
    assert(l.adet == 0 && l.bas == NULL && l.son == NULL);

    // T13: bos listede / olmayan ID silme
    assert(!kitapSil(l, 999));

    listeyiTemizle(l);
}

static void testListelemeAnalizEsikVeAktarma() {
    KitapListesi l;
    listeBaslat(l);

    // T1 & T2: bos liste listeleme ve analiz
    {
        CoutCapture cap;
        ileriListele(l);
        geriListele(l);
        katalogAnalizi(l);
        std::string out = cap.str();
        assert(out.find("Katalog bos") != std::string::npos);
    }

    assert(kitapSonaEkle(l, 101, "Veri Yapilari", "Ali Yilmaz", 350));
    assert(kitapSonaEkle(l, 102, "C++ Programlama", "Ayse Kaya", 420));
    assert(kitapSonaEkle(l, 103, "Algoritma Analizi", "Mehmet Demir", 510));
    assert(kitapSonaEkle(l, 104, "Veritabani Sistemleri", "Zeynep Arslan", 280));
    assert(kitapSonaEkle(l, 105, "Isletim Sistemleri", "Can Ozturk", 600));

    // T14: ileri ve geri listeleme ters sirada
    {
        CoutCapture capIleri;
        ileriListele(l);
        std::string fOut = capIleri.str();
        assert(fOut.find("101") < fOut.find("103") && fOut.find("103") < fOut.find("105"));

        CoutCapture capGeri;
        geriListele(l);
        std::string bOut = capGeri.str();
        assert(bOut.find("105") < bOut.find("103") && bOut.find("103") < bOut.find("101"));
    }

    // T15: toplam=5, toplamSayfa=2160, ort=432.00, min=280(104), max=600(105)
    {
        CoutCapture cap;
        katalogAnalizi(l);
        std::string out = cap.str();
        assert(out.find("5") != std::string::npos);
        assert(out.find("2160") != std::string::npos);
        assert(out.find("432.00") != std::string::npos);
        assert(out.find("Veritabani Sistemleri") != std::string::npos);
        assert(out.find("Isletim Sistemleri") != std::string::npos);
    }

    // T16 & T17: esik listeleme
    {
        CoutCapture cap;
        esikUstuListele(l, 400);
        std::string out = cap.str();
        assert(out.find("102") != std::string::npos);
        assert(out.find("103") != std::string::npos);
        assert(out.find("105") != std::string::npos);
        assert(out.find("101") == std::string::npos);
        assert(out.find("104") == std::string::npos);
    }
    {
        CoutCapture cap;
        esikUstuListele(l, 9999);
        assert(cap.str().find("Esigi asan kitap yok") != std::string::npos);
    }

    // listedenDiziyeAktar: sinir durumlari ve tam kopya
    Kitap dizi[10];
    assert(listedenDiziyeAktar(l, dizi, 0) == 0);
    assert(listedenDiziyeAktar(l, dizi, -3) == 0);
    assert(listedenDiziyeAktar(l, dizi, 2) == 2);
    assert(dizi[0].id == 101 && dizi[1].id == 102);
    assert(listedenDiziyeAktar(l, dizi, 10) == 5);
    assert(dizi[4].id == 105 && dizi[4].sayfa == 600);

    listeyiTemizle(l);
}

static void testDaireselDuyuruListesi() {
    DuyuruListesi d;
    duyuruBaslat(d);
    assert(d.bas == NULL && d.son == NULL && d.adet == 0);

    // T20: bos duyuru listesi
    {
        CoutCapture cap;
        duyuruTamTur(d);
        assert(cap.str().find("Duyuru yok") != std::string::npos);
    }

    // Gecersiz no veya bos metin eklenmemeli
    duyuruEkle(d, 0, "Gecersiz no");
    duyuruEkle(d, 1, "");
    assert(d.adet == 0 && d.bas == NULL);

    // T19: tek duyuru (kendini gosterir, bir kez yazdirir)
    duyuruEkle(d, 1, "Kutuphane cumartesi acik");
    assert(d.adet == 1 && d.bas == d.son && d.bas->next == d.bas);
    {
        CoutCapture cap;
        duyuruTamTur(d);
        std::string out = cap.str();
        assert(out.find("Kutuphane cumartesi acik") != std::string::npos);
    }

    // T18: coklu duyuru tam tur ve son->next == bas
    duyuruEkle(d, 2, "Yeni kitaplar geldi");
    duyuruEkle(d, 3, "Sinav haftasi 24 saat acik");
    assert(d.adet == 3 && d.son->next == d.bas);
    {
        CoutCapture cap;
        duyuruTamTur(d);
        std::string out = cap.str();
        size_t p1 = out.find("Kutuphane cumartesi acik");
        size_t p2 = out.find("Yeni kitaplar geldi");
        size_t p3 = out.find("Sinav haftasi 24 saat acik");
        assert(p1 != std::string::npos && p2 != std::string::npos && p3 != std::string::npos);
        assert(p1 < p2 && p2 < p3);
        assert(out.find("Kutuphane cumartesi acik", p1 + 1) == std::string::npos);
    }

    duyuruTemizle(d);
    assert(d.bas == NULL && d.son == NULL && d.adet == 0);
}

static void testDosyaIslemleri() {
    const std::string testDosya = "test_katalog_tmp.txt";
    const std::string bosDosya = "test_bos_tmp.txt";
    const std::string bozukDosya = "test_bozuk_tmp.txt";
    std::remove(testDosya.c_str());
    std::remove(bosDosya.c_str());
    std::remove(bozukDosya.c_str());

    // T23: olmayan dosya okuma
    {
        CoutCapture cap;
        assert(!katalogDosyadanOkuYazdir("olmayan_dosya_xyz.txt"));
        assert(cap.str().find("Dosya bulunamadi") != std::string::npos);
    }

    // T26: bos dosya okuma
    {
        std::ofstream f(bosDosya.c_str());
        f.close();
        CoutCapture cap;
        assert(katalogDosyadanOkuYazdir(bosDosya));
        assert(cap.str().find("Dosya bos") != std::string::npos);
    }

    // T27: bozuk satir okuma (cokme olmadan atlanmali, gecerli satir okunmali)
    {
        std::ofstream f(bozukDosya.c_str());
        f << "abc|x\n";
        f << "101|Ad|Yazar|sayidegil\n";
        f << "0|SifirId|Yazar|100\n";
        f << "102|C++ Programlama|Ayse Kaya|420\n";
        f.close();

        CoutCapture cap;
        assert(katalogDosyadanOkuYazdir(bozukDosya));
        std::string out = cap.str();
        assert(out.find("102") != std::string::npos);
        assert(out.find("C++ Programlama") != std::string::npos);
    }

    // T21, T22, T30: yazip tekrar okuma
    KitapListesi l;
    listeBaslat(l);
    assert(kitapSonaEkle(l, 101, "Veri Yapilari", "Ali Yilmaz", 350));
    assert(kitapSonaEkle(l, 102, "C++ Programlama", "Ayse Kaya", 420));
    assert(katalogDosyayaYaz(l, testDosya));

    {
        CoutCapture cap;
        assert(katalogDosyadanOkuYazdir(testDosya));
        std::string out = cap.str();
        assert(out.find("101") != std::string::npos);
        assert(out.find("Veri Yapilari") != std::string::npos);
        assert(out.find("102") != std::string::npos);
        assert(out.find("C++ Programlama") != std::string::npos);
    }

    listeyiTemizle(l);
    std::remove(testDosya.c_str());
    std::remove(bosDosya.c_str());
    std::remove(bozukDosya.c_str());
}

static void testMenuGecersizGirisVeBoslukluAd() {
    KitapListesi kitaplar;
    DuyuruListesi duyurular;
    listeBaslat(kitaplar);
    duyuruBaslat(duyurular);

    // ornekVeriYukle idempotent calismali ve sonrasinda yeni ekleme yapilabilmeli
    ornekVeriYukle(kitaplar, duyurular);
    assert(kitaplar.adet == 5 && duyurular.adet == 3);
    ornekVeriYukle(kitaplar, duyurular);
    assert(kitaplar.adet == 5 && duyurular.adet == 3);
    assert(kitapSonaEkle(kitaplar, 106, "Ek Kitap", "Yeni Yazar", 220));
    duyuruEkle(duyurular, 4, "Ek duyuru");
    assert(kitaplar.adet == 6 && duyurular.adet == 4);

    listeyiTemizle(kitaplar);
    duyuruTemizle(duyurular);

    // T24: gecersiz menu secimleri (abc, 99, 13, -1)
    {
        CinFeed in("abc\n99\n13\n-1\n0\n");
        CoutCapture cap;
        modul1Menu(kitaplar, duyurular);
        assert(cap.str().find("Gecersiz secim") != std::string::npos);
    }

    // T28: gecersiz ID/sayfa ve '|' iceren metin girisinde kayit eklenmez
    {
        CinFeed in("1\nabc\n1\n0\n1\n201\nBad|Title\n0\n");
        CoutCapture cap;
        modul1Menu(kitaplar, duyurular);
        assert(kitaplar.adet == 0);
    }

    // T29: bosluklu ad girisi
    {
        CinFeed in("2\n202\nVeri Yapilari\nAli Yilmaz\n350\n0\n");
        CoutCapture cap;
        modul1Menu(kitaplar, duyurular);
        Kitap* k = kitapBul(kitaplar, 202);
        assert(k != NULL && k->ad == "Veri Yapilari" && k->yazar == "Ali Yilmaz" && k->sayfa == 350);
        assert(kitaplar.adet == 1);
    }

    listeyiTemizle(kitaplar);
    duyuruTemizle(duyurular);
}

int main() {
    testBasaVeSonaEkle();
    testOncesineEkleVeSil();
    testListelemeAnalizEsikVeAktarma();
    testDaireselDuyuruListesi();
    testDosyaIslemleri();
    testMenuGecersizGirisVeBoslukluAd();
    std::cout << "Tum Task 1-6 testleri basarili.\n";
    return 0;
}
