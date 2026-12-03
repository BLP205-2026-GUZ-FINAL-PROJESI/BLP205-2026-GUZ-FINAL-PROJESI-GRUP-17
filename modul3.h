#ifndef MODUL3_H
#define MODUL3_H

#include "modul1.h"

// Bubble Sort: Kitaplari sayfa sayisina gore kucukten buyuge siralar
void bubbleSortSayfa(Kitap dizi[], int n, int& karsilastirma, int& takas);

// Insertion Sort: Kitaplari sayfa sayisina gore kucukten buyuge siralar
void insertionSortSayfa(Kitap dizi[], int n, int& karsilastirma, int& kaydirma);

// Quick Sort: Kitaplari ID degerine gore kucukten buyuge siralar
void quickSortId(Kitap dizi[], int sol, int sag, int& karsilastirma, int& takas);

// Binary Search: ID'ye gore sirali dizide arama yapar, indeks veya -1 dondurur
int binarySearchId(const Kitap dizi[], int n, int arananId, int& adimSayisi);

// Modul 3 alt menusu
void modul3Menu(const KitapListesi& kitaplar);

#endif
