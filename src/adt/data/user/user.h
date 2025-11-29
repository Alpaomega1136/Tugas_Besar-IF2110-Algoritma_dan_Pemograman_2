#ifndef USER_H
#define USER_H

#include "adt/boolean.h"
#include "utils/string.h"

// ADT User
typedef struct {
    char userId[8];     
    char username[256];
    char password[21];
    int karma;
    char createdAt[20]; // "YYYY-MM-DD HH:MM:SS"
    int postCount;
    int commentCount;
    int followersCount;
    int followingCount;
} User;

// SELEKTOR (Makro)
#define USER_ID(U) ((U)->userId)
#define USER_USERNAME(U) ((U)->username)
#define USER_PASSWORD(U) ((U)->password)
#define USER_KARMA(U) ((U)->karma)
#define USER_CREATEDAT(U) ((U)->createdAt)
#define USER_POSTCOUNT(U) ((U)->postCount)
#define USER_COMMENTCOUNT(U) ((U)->commentCount)
#define USER_FOLLOWERSCOUNT(U) ((U)->followersCount)
#define USER_FOLLOWINGCOUNT(U) ((U)->followingCount)

/* KONSTRUKTOR */

/* 
 * I.S. : User sembarang
 * F.S. : Terbentuk User dengan userId, username, password, karma, dan createdAt yang diberikan.
       Jika username, password, atau created_at lebih panjang dari kapasitas,
       akan dipotong sesuai kapasitas.
       Mengeset jumlah post, comment, follower, dan following ke 0. (tidak dimasukkan dalam parameter)
*/
void createUser(User *u, char* userId, char* username, char* password, int karma, char* createdAt);

/* SELEKTOR */

// Mengembalikkan id user
char* getUserId(User *u);
// Mengembalikkan username user
char* getUserUsername(User *u);
// Mengembalikkan password user
char* getUserPassword(User *u);
// Mengembalikkan karma user
int getUserKarma(User *u);
// Mengembalikkan waktu dibuat akun user
char* getUserCreatedAt(User *u);

/* MUTATOTR */

/* 
 * I.S. : User terdefinisi
 * F.S. : id user diubah menjadi new_id
*/
void setUserID(User *u, char* newId);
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
void setUserKarma(User *u, int newKarma);

/* INCREMENT & DECREMENT */

/*
 * I.S. : User terdefinisi
 * F.S. : postCount user bertambah 1
 */
void incrementPostCount(User *u);

/*
 * I.S. : User terdefinisi, nilai postCount > 0
 * F.S. : postCount user berkurang 1
 */
void decrementPostCount(User *u);

/*
 * I.S. : User terdefinisi
 * F.S. : commentCount user bertambah 1
 */
void incrementCommentCount(User *u);

/*
 * I.S. : User terdefinisi, nilai commentCount > 0
 * F.S. : commentCount user berkurang 1
 */
void decrementCommentCount(User *u);

/*
 * I.S. : User terdefinisi
 * F.S. : followersCount user bertambah 1
 */
void incrementFollowersCount(User *u);

/*
 * I.S. : User terdefinisi, followersCount > 0
 * F.S. : followersCount user berkurang 1
 */
void decrementFollowersCount(User *u);

/*
 * I.S. : User terdefinisi
 * F.S. : followingCount user bertambah 1
 */
void incrementFollowingCount(User *u);

/*
 * I.S. : User terdefinisi, followingCount > 0
 * F.S. : followingCount user berkurang 1
 */
void decrementFollowingCount(User *u);

#endif