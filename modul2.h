#ifndef MODUL2_H
#define MODUL2_H

#include <string>

// Bagli liste tabanli yigin dugumu (islem gecmisi kaydi)
struct IslemDugumu {
    std::string aciklama;
    IslemDugumu* next;
};

// Islem gecmisini tutan bagli liste tabanli yigin (LIFO)
struct IslemYigini {
    IslemDugumu* top;
    int adet;
};

// Bagli liste tabanli kuyruk dugumu (odunc kitap bekleyen ogrenci kaydi)
struct OgrenciDugumu {
    std::string ogrenciNo;
    std::string adSoyad;
    std::string talepEdilenKitap;
    OgrenciDugumu* next;
};

// Odunc sirasini yoneten bagli liste tabanli kuyruk (FIFO)
struct OduncKuyrugu {
    OgrenciDugumu* front;
    OgrenciDugumu* rear;
    int adet;
};

// Yigin (Stack) islemleri
void yiginBaslat(IslemYigini& y);
bool yiginBosMu(const IslemYigini& y);
bool yiginPush(IslemYigini& y, const std::string& aciklama);
bool yiginPop(IslemYigini& y, std::string& cikanAciklama);
bool yiginPeek(const IslemYigini& y, std::string& ustAciklama);
void yiginListele(const IslemYigini& y);
void yiginTemizle(IslemYigini& y);

// Kuyruk (Queue) islemleri
void kuyrukBaslat(OduncKuyrugu& k);
bool kuyrukBosMu(const OduncKuyrugu& k);
bool kuyrukEnqueue(OduncKuyrugu& k,
                   const std::string& ogrenciNo,
                   const std::string& adSoyad,
                   const std::string& talepEdilenKitap);
bool kuyrukDequeue(OduncKuyrugu& k,
                   std::string& ogrenciNo,
                   std::string& adSoyad,
                   std::string& talepEdilenKitap);
void kuyrukListele(const OduncKuyrugu& k);
void kuyrukTemizle(OduncKuyrugu& k);

// Modul 2 alt menusu
void modul2Menu(OduncKuyrugu& kuyruk, IslemYigini& yigin);

#endif
