#ifndef LISTDINUSER_H
#define LISTDINUSER_H

#include "adt/boolean.h"
#include "user.h"
#include "utils/string.h"
#include "utils/TextUserInterface.h"

/* ListUser menggunakan list dinamis */
typedef struct {
    User *buffer;       
    int nEff; // Jumlah user saat ini
    int capacity; // Ukuran maksimum buffer
} ListUser;

// SELEKTOR (Makro)
#define NEFF(l) (l).nEff
#define BUFFER(l) (l).buffer
#define ELMT(l, i) (l).buffer[i]
#define CAPACITY(l) (l).capacity

/*
 * Membuat ListUser baru dengan kapasitas 'capacity'
 * I.S. : list sembarang
 * F.S. : Terbentuk list dengan kapasitas capacity, panjang 0, dan memori teralokasi
 */
void createListUser(ListUser* l, int capacity);

/*
 * Dealokasi ListUser
 * I.S. : list terdefinisi dan mungkin terisi elemen
 * F.S. : Memori list dibebaskan, length dan capacity diset ke 0
 */
void dealloctListUser(ListUser* l);

/* Mengecek apakah list kosong, return true jika length = 0 */
boolean isEmptyListUser(ListUser l);

/* Mengecek apakah list terisi penuh, return true jika length = capacity */
boolean isFullListUser(ListUser l);

/*
 * Menambahkan User baru ke akhir list
 * I.S. : list terdefinisi, mungkin penuh
 * F.S. : newUser ditambahkan ke list. Jika kapasita penuh, kapasitas ditambahkan, lalu newUser ditambahkan
 */
void insertLastUser(ListUser* l, User newUser);

/* Mencari index dari user dengan username tertentu */
int searchUserUsername(ListUser l, char* username);

/* Mencari password dari user dengan username tertentu */
char* findPasswordByUsername(ListUser l, char* username);

#endif