#ifndef LISTDINUSER_H
#define LISTDINUSER_H

#include "adt/boolean.h"
#include "user.h"
#include "utils/string.h"
#include "utils/TextUserInterface.h"

#define MAX_CAPACITY 1024

/* ListUser menggunakan list dinamis */
typedef struct {
    User buffer[MAX_CAPACITY];       
    int nEff; // Jumlah user saat ini
} ListUser;

// SELEKTOR (Makro)
#define NEFF(l) (l).nEff
#define BUFFER(l) (l).buffer
#define ELMT(l, i) (l).buffer[i]

/*
 * Membuat ListUser baru dengan kapasitas 'capacity'
 * I.S. : list sembarang
 * F.S. : Terbentuk list dengan panjang (nEff) = 0
 */
void createListUser(ListUser* l);

/* Mengecek apakah list kosong, return true jika nEff = 0 */
boolean isEmptyListUser(ListUser l);

/* Mengecek apakah list terisi penuh, return true jika nEff = MAX_CAPACITY */
boolean isFullListUser(ListUser l);

/*
 * Menambahkan User baru ke akhir list
 * I.S. : list terdefinisi, mungkin penuh
 * F.S. : newUser ditambahkan ke list. Jika kapasita penuh, akan ditampilkan pesan bahwa list sudah penuh.
 */
void insertLastUser(ListUser *l, User newUser);

/* Mencari index dari user dengan username tertentu (case-sensitive) */
int searchUserUsername(ListUser l, char* username);

/* Mencari userid dari list */
int searchUserId(ListUser l, char* userId);

/* Mencari password dari user dengan username tertentu */
char* findPasswordByUsername(ListUser *l, char* username);

/* Mencari user dengan diketahui ID */
User* getUserByID(ListUser* listUser, const char* userID);

User* getUserByIndeks(ListUser* listUser, int indeks);

User* getUserByUsername(ListUser* listUser, char* username);

#endif