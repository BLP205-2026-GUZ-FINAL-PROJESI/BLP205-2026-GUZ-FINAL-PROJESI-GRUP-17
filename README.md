# BLP205-2026-GUZ-FINAL-PROJESI-GRUP-17
**Kampüs Kütüphanesi ve Öğrenci Hizmetleri Otomasyonu (BLP 205 - Veri Yapıları Final Projesi)**

## Derleme ve Çalıştırma

C++11 veya üzeri bir derleyici (`g++` veya MSVC) ile derlenir:

```bash
# Ana program
g++ -std=c++11 main.cpp modul1.cpp modul2.cpp modul3.cpp modul4.cpp -o kutuphane
./kutuphane

# Modül 1 birim testleri
g++ -std=c++11 modul1.cpp tests/modul1_test.cpp -o modul1_test
./modul1_test

# Modül 2 birim testleri
g++ -std=c++11 modul2.cpp tests/modul2_test.cpp -o modul2_test
./modul2_test

# Modül 3 birim testleri
g++ -std=c++11 modul1.cpp modul3.cpp tests/modul3_test.cpp -o modul3_test
./modul3_test

# Modül 4 birim testleri
g++ -std=c++11 modul4.cpp tests/modul4_test.cpp -o modul4_test
./modul4_test
```

## Modül 1: Kitap Kataloğu, Duyurular ve Dosya İşlemleri

- **Amaç:** Kitap kataloğunu, kampüs kütüphanesi duyurularını ve katalog dosya kaydını yönetmek.
- **Veri Yapıları (`modul1.h`):**
  - `Kitap` / `KitapListesi`: Çift yönlü doğrusal bağlı liste (`bas`, `son`, `adet`). Baştan sona (`next`) ve sondan başa (`prev`) gezinme, başa/sona/hedef ID öncesine ekleme ve ID ile silme.
  - `Duyuru` / `DuyuruListesi`: Tek yönlü dairesel bağlı liste (`son->next == bas`). `do-while` ile bir tam tur yazdırma.
- **Dosya Formatı (`katalog.txt`):** Her satır `id|ad|yazar|sayfa` biçiminde saklanır.
- **Modül 1 Menü Özeti:**
  - `1.` Kitap başa ekle
  - `2.` Kitap sona ekle
  - `3.` Kitabı hedef ID öncesine ekle
  - `4.` Kitap sil (ID ile)
  - `5.` İleri listele
  - `6.` Geri listele
  - `7.` Katalog analizi (toplam, toplam sayfa, ortalama, en az/en çok sayfalı)
  - `8.` Sayfa eşiğini aşan kitaplar
  - `9.` Duyuru ekle
  - `10.` Duyuruları göster (tam tur)
  - `11.` Kataloğu dosyaya yaz (`katalog.txt`)
  - `12.` Dosyadan oku ve göster (`katalog.txt`)
  - `0.` Ana menüye dön
- **Modül 3 Entegrasyonu:** `listedenDiziyeAktar(const KitapListesi& l, Kitap dizi[], int maxAdet)` fonksiyonu bağlı listedeki kitapları kopya diziye aktarır; orijinal liste sırası bozulmaz.

## Modül 2: İşlem Geçmişi (Stack) ve Bekleme Kuyruğu (Queue)

- **Amaç:** Kütüphane işlem geçmişini LIFO mantığıyla yönetmek ve ödünç kitap bekleyen öğrencileri FIFO sırasında takip etmek.
- **Veri Yapıları (`modul2.h`):**
  - `IslemDugumu` / `IslemYigini`: Bağlı liste tabanlı yığın (`top`, `adet`). `yiginPush`, `yiginPop`, `yiginPeek`, `yiginListele` ve `yiginTemizle` işlemlerini içerir.
  - `OgrenciDugumu` / `OduncKuyrugu`: Bağlı liste tabanlı kuyruk (`front`, `rear`, `adet`). Öğrenci numarası, ad-soyad ve talep edilen kitap bilgilerini tutar; `kuyrukEnqueue`, `kuyrukDequeue`, `kuyrukListele` ve `kuyrukTemizle` işlemlerini içerir.
- **Modül 2 Menü Özeti:**
  - `1.` Ödünç sırasına öğrenci ekle (`Queue - Enqueue`, işlemi yığına kaydeder)
  - `2.` Sıradaki öğrenciye kitap ver ve çıkar (`Queue - Dequeue`, işlemi yığına kaydeder)
  - `3.` Bekleyen öğrenci kuyruğunu listele (`FIFO`)
  - `4.` İşlem geçmişini görüntüle (`Stack - LIFO`)
  - `5.` En son yapılan işlemi gör (`Stack - Peek/Top`)
  - `6.` Son işlemi geri al / yığından çıkar (`Stack - Pop/Undo`)
  - `7.` Yığına manuel işlem ekle (`Stack - Push`)
  - `0.` Ana menüye dön

## Modül 3: Sıralama ve Arama Algoritmaları

- **Amaç:** Kitap kataloğunu diziye kopyalayarak sayfa sayısına ve kitap ID'sine göre sıralamak, ardından sıralı dizi üzerinde ikili arama yapmak.
- **Veri Yapısı ve Aktarım (`modul3.h`, `modul1.h`):**
  - `listedenDiziyeAktar` ile `KitapListesi` içindeki kayıtlar dinamik bir `Kitap` dizisine aktarılır; işlem bitiminde `delete[]` ile serbest bırakılır. Orijinal bağlı liste sırası korunur.
  - `bubbleSortSayfa`: Sayfa sayısına göre küçükten büyüğe sıralar, karşılaştırma ve takas sayısını raporlar.
  - `insertionSortSayfa`: Sayfa sayısına göre küçükten büyüğe sıralar, karşılaştırma ve kaydırma sayısını raporlar.
  - `quickSortId`: Kitap ID'sine göre küçükten büyüğe sıralar, karşılaştırma ve takas sayısını raporlar.
  - `binarySearchId`: ID'ye göre sıralı dizi üzerinde ikili arama yapar, bulunma durumunu ve adım sayısını gösterir.
- **Modül 3 Menü Özeti:**
  - `1.` Bubble Sort vs Insertion Sort (Sayfa Sayısına Göre Karşılaştırma)
  - `2.` Quick Sort (ID'ye Göre) ve Binary Search (İkili Arama)
  - `0.` Ana menüye dön

## Modül 4: Graf ve Kampüs Rota Analizi

- **Amaç:** Kampüs birimleri arasındaki yürüme mesafelerini ağırlıklı yönsüz graf olarak modellemek; BFS/DFS gezinmelerini ve Dijkstra algoritmasıyla en kısa rotayı hesaplamak.
- **Veri Yapısı ve İşlevler (`modul4.h`):**
  - `KampusGraf`: Sabit boyutlu iki boyutlu komşuluk matrisi (`komsulukMatrisi[MAKS_BINA][MAKS_BINA]`) ve bina adları dizisi (`MAKS_BINA = 10`).
  - Referans 6 birimli kampüs modeli: `Merkez Kutuphane`, `MYO Bilgisayar Laboratuvari`, `Muhendislik Binasi`, `Ogrenci Isleri`, `Yemekhane ve Sosyal Alan`, `Konferans Salonu`.
  - `komsulukMatrisiniYazdir`: Komşuluk matrisini metre cinsinden tablo hâlinde yazdırır (`0` doğrudan yol olmadığını belirtir).
  - `grafBFS`: Sabit boyutlu FIFO kuyruk ile seçilen başlangıç binasından genişlik öncelikli gezinme yapar.
  - `grafDFS`: Özyinelemeli yardımcı fonksiyon (`dfsYardimci`) ile derinlik öncelikli gezinme yapar.
  - `dijkstraEnKisaRota`: Başlangıç ve hedef bina arasındaki en kısa mesafeyi ve izlenen rotayı hesaplar.
- **Modül 4 Menü Özeti:**
  - `1.` Kampüs binaları komşuluk matrisini görüntüle (2B Dizi)
  - `2.` Graf BFS (Genişlik Öncelikli Arama) gezinmesi
  - `3.` Graf DFS (Derinlik Öncelikli Arama) gezinmesi
  - `4.` İki kampüs binası arası en kısa rota (Dijkstra algoritması)
  - `0.` Ana menüye dön

## Örnek Kullanım

Program başlangıçta 5 örnek kitap (`101`–`105`) ve 3 örnek duyuru ile açılır; istenirse menüden yeni kitap ve duyurular da eklenebilir. Ana menüden `1` (Modül 1) seçilip ileri listeleme (`5`), katalog analizi (`7`) ve dairesel duyuru turu (`10`) çalıştırıldığında elde edilen örnek çıktı:

```text
=== KAMPUS KUTUPHANESI VE OGRENCI HIZMETLERI ===
1. Modul 1: Kitap Katalogu ve Duyurular
...
Secim: 1

Secim: 5
ID: 101 | Ad: Veri Yapilari | Yazar: Ali Yilmaz | Sayfa: 350
ID: 102 | Ad: C++ Programlama | Yazar: Ayse Kaya | Sayfa: 420
ID: 103 | Ad: Algoritma Analizi | Yazar: Mehmet Demir | Sayfa: 510
ID: 104 | Ad: Veritabani Sistemleri | Yazar: Zeynep Arslan | Sayfa: 280
ID: 105 | Ad: Isletim Sistemleri | Yazar: Can Ozturk | Sayfa: 600

Secim: 7
Toplam kitap: 5
Toplam sayfa: 2160
Ortalama sayfa: 432.00
En az sayfali: Veritabani Sistemleri (280 sayfa)
En cok sayfali: Isletim Sistemleri (600 sayfa)

Secim: 10
[1] Kutuphane cumartesi gunleri 09:00-17:00 arasi aciktir.
[2] Yeni donem veri yapilari kitaplari raflara eklendi.
[3] Sinav haftasinda okuma salonu 24 saat acik olacaktir.
```

## Testler ve Ekran Görüntüleri

- Tüm test senaryoları ve sonuçları [TEST_SENARYOLARI.md](TEST_SENARYOLARI.md) dosyasında yer almaktadır.

### Ana Menü

![Ana Menü](screenshots/ana_menu.png)

### Modül 1 Ekran Görüntüleri

![Modül 1 Menü](screenshots/modul1_menu.png)

![Modül 1 Katalog Analizi](screenshots/modul1_katalog_analizi.png)

### Modül 2 Ekran Görüntüleri

![Modül 2 Menü](screenshots/modul2_menu.jpg)

![Modül 2 İşlem Geçmişi (Stack - LIFO)](screenshots/modul2_stack_lifo.jpg)

### Modül 3 Ekran Görüntüsü

![Modül 3 Quick Sort (ID'ye Göre)](screenshots/modul3_quicksort.png)

### Modül 4 Ekran Görüntüsü

![Modül 4 Komşuluk Matrisi](screenshots/modul4_komsuluk_matrisi.png)

## Bilinen Sınırlılıklar

- Dosya ayıracı olarak `|` kullanıldığı için kitap adı ve yazar adında `|` karakteri kabul edilmez.
- Aynı kitap ID'si ile ikinci kez ekleme engellenir; ID ve sayfa sayısı pozitif tamsayı olmalıdır.
- Kod içindeki tüm tanımlayıcılar, yorumlar ve konsol mesajları yalnızca ASCII karakterlerden oluşur.
- Kampüs grafı en fazla `MAKS_BINA = 10` bina (düğüm) destekler ve kenar ağırlıkları pozitif tam sayıdır.
