#include "../modul1.h"
#include <cassert>
#include <iostream>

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

int main() {
    testBasaVeSonaEkle();
    std::cout << "Tum Task 1 testleri basarili.\n";
    return 0;
}
