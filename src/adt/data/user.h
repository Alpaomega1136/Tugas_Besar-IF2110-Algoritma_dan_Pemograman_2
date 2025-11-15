#ifndef __USER_H__
#define __USER_H__

#include "adt/boolean.h"
#include <stdlib.h> 
#include <stdio.h>  

/* * Definisi Tipe Data User
 * Menyimpan informasi satu user, sesuai 'users.csv'
 */
typedef struct {
    char user_id[10];     
    char username[255];
    char password[20];
    int karma;
    char created_at[20]; // "YYYY-MM-DD HH:MM:SS"
} User;

/* ListUser (List Dinamis) untuk menyimpan semua data user di memori */
typedef struct {
    User* buffer;       
    int length;         // Jumlah user saat ini
    int capacity;       // Ukuran maksimum buffer
} ListUser;

/*
 * Membuat ListUser baru dengan kapasitas 'capacity'
 * I.S. : list sembarang
 * F.S. : list->buffer teralokasi, list->length = 0, list->capacity = capacity
 */
void CreateListUser(ListUser* list, int capacity);

/*
 * Menambahkan User baru ke akhir ListUser
 * I.S. : list terdefinisi, mungkin penuh
 * F.S. : newUser ditambahkan ke list jika kapasitas masih ada
 */
void InsertUser(ListUser* list, User newUser);


#endif