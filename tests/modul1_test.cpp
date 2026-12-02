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

int main() {
    testBasaVeSonaEkle();
    testOncesineEkleVeSil();
    std::cout << "Tum Task 1-2 testleri basarili.\n";
    return 0;
}
