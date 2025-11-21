#include "../data/user/list-user.h"
#include "core/pengguna/pengguna.h"

// display user profile
void displayUser(User u) {
    printf("\n--- Detail User ---\n");
    printf("ID: %s\n", getUserId(&u));
    printf("Username: %s\n", getUserUsername(&u));
    printf("Password: %s\n", getUserPassword(&u));
    printf("Karma: %d\n", getUserKarma(&u));
    printf("Created At: %s\n", getUserCreatedAt(&u));
    printf("Post Count: %d\n", USER_POSTCOUNT(&u));
    printf("Comment Count: %d\n", USER_COMMENTCOUNT(&u));
    printf("Followers: %d\n", USER_FOLLOWERSCOUNT(&u));
    printf("Following: %d\n", USER_FOLLOWINGCOUNT(&u));
    printf("-------------------\n");
}

int main(){
    User newUser;
    User newUser2;
    ListUser l;
    createListUser(&l);
    printf("List kosong : %s\n", isEmptyListUser(l) ? "ya" : "tidak");
    printf("----------------------------------------\n");

    // Buat user 1
    char userId[8];
    char createdAt[20];
    int index = NEFF(l) + 1;

    generateUserId(userId, index);
    formatCurrentTime(createdAt);

    printf("Membuat user 1...\n");
    createUser(&newUser, userId, "testuser1", "tes@user1", 0, createdAt);
    displayUser(newUser);

    // operasi increment & decrement jumlah count
    printf("Melakukan Increment & Decrement jumlah count pada newUser:\n");
    setUserKarma(&newUser, 50);
    incrementPostCount(&newUser);
    incrementFollowersCount(&newUser);
    incrementFollowersCount(&newUser);
    displayUser(newUser); // display user

    // add user to list
    printf("Memasukkan newUser ke ListUser...\n");
    insertLastUser(&l, newUser);
    printf("User '%s' berhasil ditambahkan. Neff sekarang: %d\n", getUserUsername(&newUser), NEFF(l));
    printf("----------------------------------------\n");

    // Pembuatan dan Pemasukan User Kedua (newUser2)
    char userId2[8];
    char createdAt2[20];
    int index2 = NEFF(l) + 1;

    generateUserId(userId2, index2); 
    formatCurrentTime(createdAt2);
    createUser(&newUser2, userId2, "testuser2", "tes@user2", 999, createdAt2);
    
    printf("Membuat & Memasukkan User Kedua:\n");
    insertLastUser(&l, newUser2);
    printf("User '%s' berhasil ditambahkan. Neff sekarang: %d\n", getUserUsername(&newUser2), NEFF(l));
    printf("----------------------------------------\n");

    // Mencari username
    char* targetUsername = "testuser2";
    printf("Mencari User dengan username '%s'...\n", targetUsername);
    int foundIndex = searchUserUsername(l, targetUsername);

    if (foundIndex != -1) {
        printf("User ditemukan di indeks ke-%d.\n", foundIndex);
        User foundUser = ELMT(l, foundIndex);
        
        // Operasi Selektor pada List
        char* password = findPasswordByUsername(l, targetUsername);
        printf("Password: %s\n", password);

        // Contoh modifikasi user yang ada di list
        incrementCommentCount(&ELMT(l, foundIndex));
        printf("Comment Count user '%s' di list berhasil di-increment.\n", targetUsername);
        printf("Comment Count baru: %d\n", USER_COMMENTCOUNT(&ELMT(l, foundIndex)));

    } else {
        printf("User '%s' tidak ditemukan.\n", targetUsername);
    }
    printf("----------------------------------------\n");

    // Display all user dalam list
    printf("Menampilkan Data Semua User di List:\n");
    for (int i = 0; i < NEFF(l); i++) {
        printf("Index %d:\n", i);
        printf("ID: %s, Username: %s, Karma: %d, Post: %d, Comment: %d, Followers: %d, Following: %d\n", 
               USER_ID(&ELMT(l, i)), 
               USER_USERNAME(&ELMT(l, i)), 
               USER_KARMA(&ELMT(l, i)), 
               USER_POSTCOUNT(&ELMT(l, i)),
               USER_COMMENTCOUNT(&ELMT(l, i)),
               USER_FOLLOWERSCOUNT(&ELMT(l, i)),
               USER_FOLLOWINGCOUNT(&ELMT(l, i)));
    }
    printf("----------------------------------------\n");

    return 0;
}

/* Cara menjalankan
 * gcc -o test_user adt/testing/testing-user.c core/pengguna/pengguna.c adt/data/user/user.c adt/data/user/list-user.c adt/mesin/mesinkata.c adt/mesin/mesinkarakter.c adt/mesin/mesinfile.c utils/string.c utils/TextUserInterface.c -I. -Iadt -Icore -Iutils -Iadt/data -Iadt/data/user -Iadt/mesin -Icore/pengguna
 * 
 * Hasilnya :
List kosong : ya
----------------------------------------
Membuat user 1...

--- Detail User ---
ID: USER001
Username: testuser1
Password: tes@user1
Karma: 0
Created At: 2025-11-18 15:46:24
Post Count: 0
Comment Count: 0
Followers: 0
Following: 0
-------------------
Melakukan Increment & Decrement jumlah count pada newUser:

--- Detail User ---
ID: USER001
Username: testuser1
Password: tes@user1
Karma: 50
Created At: 2025-11-18 15:46:24
Post Count: 1
Comment Count: 0
Followers: 2
Following: 0
-------------------
Memasukkan newUser ke ListUser...
User 'testuser1' berhasil ditambahkan. Neff sekarang: 1
----------------------------------------
Membuat & Memasukkan User Kedua:
User 'testuser2' berhasil ditambahkan. Neff sekarang: 2
----------------------------------------
Mencari User dengan username 'testuser2'...
User ditemukan di indeks ke-1.
Password: (null)
Comment Count user 'testuser2' di list berhasil di-increment.
Comment Count baru: 1
----------------------------------------
Menampilkan Data Semua User di List:
Index 0:
ID: USER001, Username: testuser1, Karma: 50, Post: 1, Comment: 0, Followers: 2, Following: 0
Index 1:
ID: USER002, Username: testuser2, Karma: 999, Post: 0, Comment: 1, Followers: 0, Following: 0
----------------------------------------
 */

