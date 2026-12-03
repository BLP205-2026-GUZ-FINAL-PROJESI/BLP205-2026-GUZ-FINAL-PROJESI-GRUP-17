# Modül 1 Test Senaryoları (T1–T30)

Derleme ve çalıştırma:
```bash
g++ -std=c++11 -Wall -Wextra modul1.cpp tests/modul1_test.cpp -o modul1_test.exe
./modul1_test.exe
```

| # | Test | Girdi / Koşul | Beklenen | Gerçekleşen |
|---|---|---|---|---|
| T1 | Boş liste listeleme | Boşken `ileriListele` / `geriListele` | `"Katalog bos"` mesajı, hata yok | Geçti (`tests/modul1_test.cpp`) |
| T2 | Boş liste analiz | Boşken `katalogAnalizi` | `"Katalog bos"`, sıfıra bölme yok | Geçti (`tests/modul1_test.cpp`) |
| T3 | Başa ekleme | ID 101, sonra 100 | 100 liste başında, `prev == NULL` | Geçti (`tests/modul1_test.cpp`) |
| T4 | Sona ekleme | ID 102 | Liste sonunda, `next == NULL` | Geçti (`tests/modul1_test.cpp`) |
| T5 | Hedef öncesine ekleme (ortada) | Hedef 102, yeni 103 | `101 -> 103 -> 102`, `prev/next` tutarlı | Geçti (`tests/modul1_test.cpp`) |
| T6 | Hedef = ilk düğüm | Hedef 101, yeni 104 | 104 başa gelir, `bas` güncel | Geçti (`tests/modul1_test.cpp`) |
| T7 | Olmayan hedef | Hedef 999 | Hata mesajı, `false`, liste değişmez | Geçti (`tests/modul1_test.cpp`) |
| T8 | Aynı ID ekleme | Var olan ID (101/102) | Reddedilir (`false`), `adet` değişmez | Geçti (`tests/modul1_test.cpp`) |
| T9 | İlk düğümü silme | İlk ID (104) | `bas` güncellenir, `bas->prev == NULL` | Geçti (`tests/modul1_test.cpp`) |
| T10 | Orta düğümü silme | Ortadaki ID (103) | `prev/next` doğru bağlanır | Geçti (`tests/modul1_test.cpp`) |
| T11 | Son düğümü silme | Son ID (102) | `son` güncellenir, `son->next == NULL` | Geçti (`tests/modul1_test.cpp`) |
| T12 | Tek elemanlı listede silme | Tek ID (101) | Liste boşalır (`bas`/`son` NULL, `adet=0`) | Geçti (`tests/modul1_test.cpp`) |
| T13 | Olmayan ID silme | ID 999 | `"Kitap bulunamadi"`, `false` | Geçti (`tests/modul1_test.cpp`) |
| T14 | İleri / geri tutarlılığı | 5 örnek kitap | İleri `101..105`, geri `105..101` | Geçti (`tests/modul1_test.cpp`) |
| T15 | Analiz doğruluğu | 5 örnek kitap (2160 sayfa) | Toplam 5, 2160, ort `432.00`, min 280, max 600 | Geçti (`tests/modul1_test.cpp`) |
| T16 | Eşik listeleme | Eşik 400 | Yalnızca 102 (420), 103 (510), 105 (600) | Geçti (`tests/modul1_test.cpp`) |
| T17 | Eşiği aşan yok | Eşik 9999 | `"Esigi asan kitap yok"` | Geçti (`tests/modul1_test.cpp`) |
| T18 | Dairesel tam tur | 3 duyuru, `duyuruTamTur` | 3 kayıt 1 kez yazdırılır, sonsuz döngü yok | Geçti (`tests/modul1_test.cpp`) |
| T19 | Tek duyuru | 1 duyuru, `duyuruTamTur` | 1 kez yazdırılır, `bas->next == bas` | Geçti (`tests/modul1_test.cpp`) |
| T20 | Boş duyuru | Boş liste, `duyuruTamTur` | `"Duyuru yok"` | Geçti (`tests/modul1_test.cpp`) |
| T21 | Dosyaya yazma | `katalogDosyayaYaz` | Dosya oluşur, `id\|ad\|yazar\|sayfa` | Geçti (`tests/modul1_test.cpp` & `kutuphane.exe`) |
| T22 | Dosyadan okuma | `katalogDosyadanOkuYazdir` | Kayıtlar ekranda gösterilir | Geçti (`tests/modul1_test.cpp` & `kutuphane.exe`) |
| T23 | Olmayan dosya | Var olmayan dosya adı | `"Dosya bulunamadi"`, `false`, çökme yok | Geçti (`tests/modul1_test.cpp`) |
| T24 | Geçersiz menü | `abc`, `99`, `-1` | `"Gecersiz secim"`, program devam eder | Geçti (`tests/modul1_test.cpp`) |
| T25 | Çıkış ve bellek temizleme | `0` ile çıkış | `listeyiTemizle` ve `duyuruTemizle` çalışır | Geçti (`tests/modul1_test.cpp` & `kutuphane.exe`) |
| T26 | Boş dosya okuma | İçi boş dosya | `"Dosya bos"` mesajı, çökme yok | Geçti (`tests/modul1_test.cpp`) |
| T27 | Bozuk satır okuma | `abc\|x`, sayı olmayan alan, `0` ID | Bozuk satırlar uyarı ile atlanır, geçerli satır okunur | Geçti (`tests/modul1_test.cpp`) |
| T28 | Geçersiz sayı / `\|` girişi | ID=`abc`, `ad="Bad\|Title"` | Anlaşılır mesaj, kayıt eklenmez | Geçti (`tests/modul1_test.cpp`) |
| T29 | Boşluklu ad girişi | Ad: `Veri Yapilari` | Ad tam okunur | Geçti (`tests/modul1_test.cpp`) |
| T30 | Yazıp tekrar okuma | Yazma ardından okuma | Ekrandaki kayıtlar listedekilerle aynı | Geçti (`tests/modul1_test.cpp` & `kutuphane.exe`) |

---

# Modül 2 Test Senaryoları (M2-T1–M2-T7)

Derleme ve çalıştırma:
```bash
g++ -std=c++11 -Wall -Wextra modul2.cpp tests/modul2_test.cpp -o modul2_test.exe
./modul2_test.exe
```

| # | Test | Girdi / Koşul | Beklenen | Gerçekleşen |
|---|---|---|---|---|
| M2-T1 | Boş yığın ve boş kuyruk | Boşken `yiginPeek`, `yiginPop`, `yiginListele`, `kuyrukDequeue`, `kuyrukListele` | `false` döner, `"bos"` mesajı yazdırılır, çökme yok | Geçti (`tests/modul2_test.cpp`) |
| M2-T2 | Boş girdi reddi | Boş veya yalnızca boşluk içeren alanlarla `yiginPush` / `kuyrukEnqueue` | `false` döner, kayıt eklenmez | Geçti (`tests/modul2_test.cpp`) |
| M2-T3 | Yığın LIFO sırası | 3 işlem ekleme, `yiginListele`, `yiginPeek`, 3 kez `yiginPop` | En son eklenen en üstte görünür ve ilk çıkar | Geçti (`tests/modul2_test.cpp`) |
| M2-T4 | Kuyruk FIFO sırası | 3 öğrenci (`101`, `102`, `103`) ekleme ve sırayla `kuyrukDequeue` | `101 -> 102 -> 103` sırasıyla hizmet verilir | Geçti (`tests/modul2_test.cpp`) |
| M2-T5 | Son eleman silinince `rear` sıfırlama | Kuyruktaki son eleman çıkarıldıktan sonra `104` ekleme | `front == NULL` ve `rear == NULL` olur; sonraki `enqueue` sorunsuz çalışır | Geçti (`tests/modul2_test.cpp`) |
| M2-T6 | Bellek temizleme ve yeniden kullanım | Dolu yığın ve kuyrukta `kuyrukTemizle` / `yiginTemizle` sonrası tekrar ekleme | Tüm düğümler `delete` edilir, `adet == 0`, işaretçiler `NULL` olur ve tekrar kullanılabilir | Geçti (`tests/modul2_test.cpp`) |
| M2-T7 | Menü akışı ve geçersiz giriş | `abc`, `99`, `1..7`, `0` menü komutları | Geçersiz girişlerde uyarı verir, tüm alt menü seçenekleri çalışır | Geçti (`tests/modul2_test.cpp` & `kutuphane.exe`) |

---

# Modül 3 Test Senaryoları (M3-T1–M3-T5)

Derleme ve çalıştırma:
```bash
g++ -std=c++11 -Wall -Wextra modul1.cpp modul3.cpp tests/modul3_test.cpp -o modul3_test
./modul3_test
```

| # | Test | Girdi / Koşul | Beklenen | Gerçekleşen |
|---|---|---|---|---|
| M3-T1 | Boş kitap listesi ve boş dizi | Boşken `modul3Menu` seçenek `1` ve `2`, `NULL`/0 boyutlu algoritma çağrıları | `"Katalog bos"` mesajı, sayaçlar `0`, `binarySearchId` `-1` döner, çökme yok | Geçti (`tests/modul3_test.cpp`) |
| M3-T2 | Tek elemanlı dizi | 1 kitaplı dizi üzerinde sıralama ve `105` / `999` araması | Sıralama sayaçları `0`, `105` indeksi `0` (`adim=1`), `999` sonucu `-1` (`adim=1`) | Geçti (`tests/modul3_test.cpp`) |
| M3-T3 | Bubble Sort vs Insertion Sort (sayfa) | Karışık sayfalı 5 kitap (`510, 350, 600, 280, 420`) ve ardından zaten sıralı dizi | Her ikisi de `280, 350, 420, 510, 600` üretir; karşılaştırma/takas/kaydırma sayıları raporlanır; orijinal liste korunur | Geçti (`tests/modul3_test.cpp` & `kutuphane`) |
| M3-T4 | Quick Sort ve Binary Search (ID) | Karışık ID'li 5 kitap (`105, 101, 104, 102, 103`), bulunan (`101, 103, 105`) ve bulunamayan (`100, 999`) ID | Quick Sort ID artan sıraya koyar; Binary Search indeks ve adım sayısını doğru döner | Geçti (`tests/modul3_test.cpp` & `kutuphane`) |
| M3-T5 | Menü akışı ve geçersiz giriş | Menüde `abc`, `99`, `1`, `2` + geçersiz ID (`abc`, `-5`) + geçerli ID (`104`, `999`), `0` | Hatalı girişlerde anlaşılır mesaj verir, geçerli seçenekler sorunsuz çalışır | Geçti (`tests/modul3_test.cpp` & `kutuphane`) |

---

# Modül 4 Test Senaryoları (M4-T1–M4-T6)

Derleme ve çalıştırma:
```bash
g++ -std=c++11 -Wall -Wextra modul4.cpp tests/modul4_test.cpp -o modul4_test
./modul4_test
```

| # | Test | Girdi / Koşul | Beklenen | Gerçekleşen |
|---|---|---|---|---|
| M4-T1 | Boş graf durumu | `grafSifirla` sonrası matris, BFS, DFS, Dijkstra ve menü `1..4` | `"Kampus graf verisi bos."` mesajı verir, çökme olmaz | Geçti (`tests/modul4_test.cpp`) |
| M4-T2 | Örnek kampüs modeli ve matris simetrisi | 6 birimlik örnek veri, `komsulukMatrisiniYazdir`, geçersiz `grafKenarEkle` | Matris simetrik (`[i][j] == [j][i]`), köşegen `0`, geçersiz kenarlar `false` | Geçti (`tests/modul4_test.cpp`) |
| M4-T3 | BFS gezinme sırası ve sınır kontrolü | Başlangıç `[1] Merkez Kutuphane`, ardından `-1` | `1 -> 2 -> 4 -> 5 -> 3 -> 6` (`6 / 6`), `-1` için uyarı mesajı | Geçti (`tests/modul4_test.cpp`) |
| M4-T4 | DFS gezinme sırası ve sınır kontrolü | Başlangıç `[1] Merkez Kutuphane`, ardından `99` | `1 -> 2 -> 3 -> 6 -> 5 -> 4` (`6 / 6`), `99` için uyarı mesajı | Geçti (`tests/modul4_test.cpp`) |
| M4-T5 | Dijkstra en kısa rota | `1 -> 1`, `1 -> 5` (250 m < 300 m), `1 -> 6` (440 m), `1 -> 99` ve kopuk graf `0 -> 2` | Doğru mesafe ve rota yazdırılır; ulaşılamayan düğümde uyarı verir | Geçti (`tests/modul4_test.cpp`) |
| M4-T6 | Menü akışı ve geçersiz giriş | `abc`, `99`, `1`, `2` (`0`, `1`), `3` (`1`), `4` (`9`, `1->9`, `1->5`), `0` | Hatalı girişlerde anlaşılır mesaj verir, `0` ile ana menüye döner | Geçti (`tests/modul4_test.cpp` & `kutuphane`) |
