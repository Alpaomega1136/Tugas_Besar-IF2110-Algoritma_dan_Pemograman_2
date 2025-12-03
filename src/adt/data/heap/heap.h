#ifndef HEAP_H
#define HEAP_H

#include "adt/data/post.h"
#include "adt/boolean.h"
#include "core/profil/profil.h"
#include "utils/string.h"
#include "utils/TextUserInterface.h"

#define HEAP_CAPACITY 1000

typedef struct {
    Post* buffer[HEAP_CAPACITY]; 
    int size;
    boolean isMaxHeap;
} Heap;

/*
 * Membuat heap baru 
 * I.S. : Heap sembarang
 * F.S. : Terbentuk heap kosong dengan kapasitas HEAP_CAPACITY,
 *        kemudian isMaxHeap disesuaikan dengan parameter
 *        Jika isMaxHeap = true, heap akan memprioritaskan nilai maksimal
 *        Jika isMaxHeap = false, heap akan memprioritaskan nilai minimum
 */
void createHeap(Heap* h, boolean isMaxHeap);

/* Mengecek apakah heap kosong, return true jika ya */
boolean isEmptyHeap(Heap h);

/* Mengecek apakah heap penuh, return true jika ya */
boolean isFullHeap(Heap h);

/*
 * Memasukkan post dalam heap
 * I.S. : Heap terdefinisi, mungkin kosong, tidak penuh
 * F.S. : Post dimasukkan ke dalam heap, posisi p diatur sedemikian sesuai
 *        berdasarkan tanggal pembuatan
 */
void insertHeap(Heap* h, Post* p);

/* Mengembalikkan pointer ke Post yang berada di atas */
Post* extractTop(Heap* h);

#endif