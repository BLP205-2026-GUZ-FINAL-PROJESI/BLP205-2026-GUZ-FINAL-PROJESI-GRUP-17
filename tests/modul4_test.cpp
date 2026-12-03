#include "../modul4.h"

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

static void testBosGrafDurumu() {
    KampusGraf graf;
    grafSifirla(graf);

    assert(grafBosMu(graf));
    assert(graf.binaSayisi == 0);
    assert(!grafKenarEkle(graf, 0, 1, 100));

    std::string out;
    {
        CoutCapture cap;
        binaListesiniYazdir(graf);
        komsulukMatrisiniYazdir(graf);
        grafBFS(graf, 0);
        grafDFS(graf, 0);
        dijkstraEnKisaRota(graf, 0, 1);
        out = cap.str();
    }
    assert(out.find("Kampus graf verisi bos.") != std::string::npos);

    std::string menuOut;
    {
        CoutCapture cap;
        CinFeed feed("1\n2\n3\n4\n0\n");
        modul4Menu(graf);
        menuOut = cap.str();
    }
    assert(menuOut.find("Kampus graf verisi bos.") != std::string::npos);

    std::cout << "[PASS] testBosGrafDurumu\n";
}

static void testOrnekGrafVeKomsulukMatrisi() {
    KampusGraf graf;
    ornekKampusVerisiYukle(graf);

    assert(!grafBosMu(graf));
    assert(graf.binaSayisi == 6);

    // Kosegen 0 ve matris simetrik olmali
    for (int i = 0; i < graf.binaSayisi; i++) {
        assert(graf.komsulukMatrisi[i][i] == 0);
        for (int j = 0; j < graf.binaSayisi; j++) {
            assert(graf.komsulukMatrisi[i][j] == graf.komsulukMatrisi[j][i]);
        }
    }

    assert(graf.komsulukMatrisi[0][1] == 120);
    assert(graf.komsulukMatrisi[0][3] == 150);
    assert(graf.komsulukMatrisi[3][4] == 100);
    assert(graf.komsulukMatrisi[0][5] == 0);

    // Gecersiz kenar eklemeleri reddedilmeli
    assert(!grafKenarEkle(graf, -1, 0, 50));
    assert(!grafKenarEkle(graf, 0, 6, 50));
    assert(!grafKenarEkle(graf, 2, 2, 50));
    assert(!grafKenarEkle(graf, 0, 5, 0));
    assert(!grafKenarEkle(graf, 0, 5, -20));

    std::string out;
    {
        CoutCapture cap;
        komsulukMatrisiniYazdir(graf);
        out = cap.str();
    }
    assert(out.find("Merkez Kutuphane") != std::string::npos);
    assert(out.find("Konferans Salonu") != std::string::npos);
    assert(out.find("120") != std::string::npos);
    assert(out.find("210") != std::string::npos);

    std::cout << "[PASS] testOrnekGrafVeKomsulukMatrisi\n";
}

static void testBfsVeDfsGezinmesi() {
    KampusGraf graf;
    ornekKampusVerisiYukle(graf);

    std::string bfsOut;
    {
        CoutCapture cap;
        grafBFS(graf, 0);
        bfsOut = cap.str();
    }
    assert(bfsOut.find("Ulasilan toplam bina sayisi: 6 / 6") != std::string::npos);
    // BFS sirasi: [1] -> [2] -> [4] -> [5] -> [3] -> [6]
    size_t b1 = bfsOut.find("[1] Merkez Kutuphane", bfsOut.find("Gezinme Sirasi:"));
    size_t b2 = bfsOut.find("[2] MYO Bilgisayar Laboratuvari");
    size_t b4 = bfsOut.find("[4] Ogrenci Isleri");
    size_t b5 = bfsOut.find("[5] Yemekhane ve Sosyal Alan");
    size_t b3 = bfsOut.find("[3] Muhendislik Binasi");
    size_t b6 = bfsOut.find("[6] Konferans Salonu");
    assert(b1 != std::string::npos && b2 != std::string::npos &&
           b4 != std::string::npos && b5 != std::string::npos &&
           b3 != std::string::npos && b6 != std::string::npos);
    assert(b1 < b2 && b2 < b4 && b4 < b5 && b5 < b3 && b3 < b6);

    std::string dfsOut;
    {
        CoutCapture cap;
        grafDFS(graf, 0);
        dfsOut = cap.str();
    }
    assert(dfsOut.find("Ulasilan toplam bina sayisi: 6 / 6") != std::string::npos);
    // DFS sirasi: [1] -> [2] -> [3] -> [6] -> [5] -> [4]
    size_t d1 = dfsOut.find("[1] Merkez Kutuphane", dfsOut.find("Gezinme Sirasi:"));
    size_t d2 = dfsOut.find("[2] MYO Bilgisayar Laboratuvari");
    size_t d3 = dfsOut.find("[3] Muhendislik Binasi");
    size_t d6 = dfsOut.find("[6] Konferans Salonu");
    size_t d5 = dfsOut.find("[5] Yemekhane ve Sosyal Alan");
    size_t d4 = dfsOut.find("[4] Ogrenci Isleri");
    assert(d1 != std::string::npos && d2 != std::string::npos &&
           d3 != std::string::npos && d6 != std::string::npos &&
           d5 != std::string::npos && d4 != std::string::npos);
    assert(d1 < d2 && d2 < d3 && d3 < d6 && d6 < d5 && d5 < d4);

    std::string invOut;
    {
        CoutCapture cap;
        grafBFS(graf, -1);
        grafDFS(graf, 99);
        invOut = cap.str();
    }
    assert(invOut.find("Gecersiz baslangic bina numarasi.") != std::string::npos);

    std::cout << "[PASS] testBfsVeDfsGezinmesi\n";
}

static void testDijkstraEnKisaRota() {
    KampusGraf graf;
    ornekKampusVerisiYukle(graf);

    // 1. Ayni baslangic ve hedef
    std::string ayniOut;
    {
        CoutCapture cap;
        dijkstraEnKisaRota(graf, 0, 0);
        ayniOut = cap.str();
    }
    assert(ayniOut.find("Toplam mesafe: 0 metre.") != std::string::npos);

    // 2. Dolayli yolun dogrudan kenardan kisa olmasi (0 -> 4: 150+100 = 250 m < 300 m)
    std::string dolayliOut;
    {
        CoutCapture cap;
        dijkstraEnKisaRota(graf, 0, 4);
        dolayliOut = cap.str();
    }
    assert(dolayliOut.find("Toplam En Kisa Mesafe: 250 metre") != std::string::npos);
    assert(dolayliOut.find("[4] Ogrenci Isleri") != std::string::npos);

    // 3. Cok adimli en kisa rota (0 -> 5: 120+180+140 = 440 m)
    std::string rotaOut;
    {
        CoutCapture cap;
        dijkstraEnKisaRota(graf, 0, 5);
        rotaOut = cap.str();
    }
    assert(rotaOut.find("Toplam En Kisa Mesafe: 440 metre") != std::string::npos);
    assert(rotaOut.find("[2] MYO Bilgisayar Laboratuvari") != std::string::npos);
    assert(rotaOut.find("[3] Muhendislik Binasi") != std::string::npos);

    // 4. Gecersiz indis
    std::string invOut;
    {
        CoutCapture cap;
        dijkstraEnKisaRota(graf, 0, 99);
        invOut = cap.str();
    }
    assert(invOut.find("Gecersiz baslangic veya hedef bina numarasi.") != std::string::npos);

    std::cout << "[PASS] testDijkstraEnKisaRota\n";
}

static void testKopukGrafVeUlasilamayanDugum() {
    KampusGraf kopukGraf;
    grafSifirla(kopukGraf);
    kopukGraf.binaSayisi = 3;
    kopukGraf.binaAdlari[0] = "Bina A";
    kopukGraf.binaAdlari[1] = "Bina B";
    kopukGraf.binaAdlari[2] = "Izole Bina C";
    assert(grafKenarEkle(kopukGraf, 0, 1, 50));

    std::string out;
    {
        CoutCapture cap;
        grafBFS(kopukGraf, 0);
        grafDFS(kopukGraf, 0);
        dijkstraEnKisaRota(kopukGraf, 0, 2);
        out = cap.str();
    }
    assert(out.find("Ulasilan toplam bina sayisi: 2 / 3") != std::string::npos);
    assert(out.find("ulasilabilir bir rota bulunamadi.") != std::string::npos);

    std::cout << "[PASS] testKopukGrafVeUlasilamayanDugum\n";
}

static void testMenuAkisiVeGecersizGiris() {
    KampusGraf graf;
    ornekKampusVerisiYukle(graf);

    std::string girdi =
        "abc\n"
        "99\n"
        "1\n"
        "2\n0\n"
        "2\n1\n"
        "3\n1\n"
        "4\n9\n"
        "4\n1\n9\n"
        "4\n1\n5\n"
        "0\n";

    std::string out;
    {
        CoutCapture cap;
        CinFeed feed(girdi);
        modul4Menu(graf);
        out = cap.str();
    }

    assert(out.find("Gecersiz sayi girisi.") != std::string::npos);
    assert(out.find("Gecersiz secim, tekrar deneyin.") != std::string::npos);
    assert(out.find("KOMSULUK MATRISI") != std::string::npos);
    assert(out.find("Gecersiz baslangic bina numarasi.") != std::string::npos);
    assert(out.find("Gecersiz hedef bina numarasi.") != std::string::npos);
    assert(out.find("BFS (GENISLIK ONCELIKLI ARAMA)") != std::string::npos);
    assert(out.find("DFS (DERINLIK ONCELIKLI ARAMA)") != std::string::npos);
    assert(out.find("Toplam En Kisa Mesafe: 250 metre") != std::string::npos);

    std::cout << "[PASS] testMenuAkisiVeGecersizGiris\n";
}

int main() {
    testBosGrafDurumu();
    testOrnekGrafVeKomsulukMatrisi();
    testBfsVeDfsGezinmesi();
    testDijkstraEnKisaRota();
    testKopukGrafVeUlasilamayanDugum();
    testMenuAkisiVeGecersizGiris();
    std::cout << "\nTum Modul 4 testleri basariyla gecti.\n";
    return 0;
}
