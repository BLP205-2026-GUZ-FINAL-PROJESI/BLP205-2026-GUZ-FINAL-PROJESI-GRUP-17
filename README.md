# BLP205-2026-GUZ-FINAL-PROJESI-GRUP-17
**Kampüs Kütüphanesi ve Öğrenci Hizmetleri Otomasyonu (BLP 205 - Veri Yapıları Final Projesi)**

## Derleme ve Çalıştırma

C++11 veya üzeri bir derleyici (`g++` veya MSVC) ile derlenir:

```bash
# Ana program
g++ -std=c++11 *.cpp -o kutuphane
./kutuphane

# Modül 1 birim testleri
g++ -std=c++11 modul1.cpp tests/modul1_test.cpp -o modul1_test
./modul1_test
```

## Modül 1: Kitap Kataloğu, Duyurular ve Dosya İşlemleri

- **Amaç:** Kitap kataloğunu, kampüs kütüphanesi duyurularını ve katalog dosya kaydını yönetmek.
- **Veri Yapıları (`modul1.h`):**
  - `Kitap` / `KitapListesi`: Çift yönlü doğrusal bağlı liste (`bas`, `son`, `adet`). Baştan sona (`next`) ve sondan başa (`prev`) gezinme, başa/sona/hedef ID öncesine ekleme ve ID ile silme.
  - `Duyuru` / `DuyuruListesi`: Tek yönlü dairesel bağlı liste (`son->next == bas`). `do-while` ile bir tam tur yazdırma.
- **Dosya Formatı (`katalog.txt`):** Her satır `id|ad|yazar|sayfa` biçiminde saklanır.
- **Modül 1 Menü Özeti:**
  1. Kitap başa ekle
  2. Kitap sona ekle
  3. Kitabı hedef ID öncesine ekle
  4. Kitap sil (ID ile)
  5. İleri listele
  6. Geri listele
  7. Katalog analizi (toplam, toplam sayfa, ortalama, en az/en çok sayfalı)
  8. Sayfa eşiğini aşan kitaplar
  9. Duyuru ekle
  10. Duyuruları göster (tam tur)
  11. Kataloğu dosyaya yaz (`katalog.txt`)
  12. Dosyadan oku ve göster (`katalog.txt`)
  13. Örnek veri yükle (5 kitap + 3 duyuru)
  0. Ana menüye dön
- **Modül 3 Entegrasyonu:** `listedenDiziyeAktar(const KitapListesi& l, Kitap dizi[], int maxAdet)` fonksiyonu bağlı listedeki kitapları kopya diziye aktarır; orijinal liste sırası bozulmaz.

## Bilinen Sınırlılıklar

- Dosya ayıracı olarak `|` kullanıldığı için kitap adı ve yazar adında `|` karakteri kabul edilmez.
- Aynı kitap ID'si ile ikinci kez ekleme engellenir; ID ve sayfa sayısı pozitif tamsayı olmalıdır.
- Kod içindeki tüm tanımlayıcılar, yorumlar ve konsol mesajları yalnızca ASCII karakterlerden oluşur.
- Modül 2, Modül 3 ve Modül 4 diğer ekip üyeleri tarafından eklenecektir.
