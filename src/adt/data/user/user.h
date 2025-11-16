#ifndef USER_H
#define USER_H

#include "adt/boolean.h"
#include "utils/string.h"

// ADT User
typedef struct {
    char userId[10];     
    char username[256];
    char password[21];
    int karma;
    char createdAt[20]; // "YYYY-MM-DD HH:MM:SS"
} User;

// SELEKTOR (Makro)
#define USER_ID(U) (U).userId
#define USER_USERNAME(U) (U).username
#define USER_PASSWORD(U) (U).password
#define USER_KARMA(U) (U).karma
#define USER_CREATEDAT(U) (U).createdAt

/* KONSTRUKTOR */

/* 
 * I.S. : User sembarang
 * F.S. : Terbentuk User dengan userId, username, password, karma, dan createdAt yang diberikan.
       Jika username, password, atau created_at lebih panjang dari kapasitas,
       akan dipotong sesuai kapasitas.
*/
void createUser(User *u, char* userId, char* username, char* password, int karma, char* createdAt);

/* SELEKTOR */

// Mengembalikkan id user
char* getUserId(User u);
// Mengembalikkan username user
char* getUserUsername(User u);
// Mengembalikkan password user
char* getUserPassword(User u);
// Mengembalikkan karma user
int getUserKarma(User u);
// Mengembalikkan waktu dibuat akun user
char* getUserCreatedAt(User u);

/* MUTATOTR */

/* 
 * I.S. : User terdefinisi
 * F.S. : id user diubah menjadi new_id
*/
void setUserID(User *u, int newId);
/*
 * I.S. : User terdefinisi
 * F.S. : username diubah menjadi new_username.
       Jika new_username lebih panjang dari kapasitas, akan dipotong.
*/
void setUserUsername(User *u, char* newUsername);
/*
 * I.S. User terdefinisi
 * F.S. password diubah menjadi new_password.
     Jika new_password lebih panjang dari kapasitas, akan dipotong.
*/
void setUserPassword(User *u, char* newPassword);
/*
 * I.S. User terdefinisi
 * F.S. karma diubah menjadi new_karma.
*/
void setUserKarma(User *u, char* newKarma);

#endif