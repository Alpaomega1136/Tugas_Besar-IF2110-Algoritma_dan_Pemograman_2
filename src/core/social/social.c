#include "social.h"

void handleFollower(Word* buffer, int wordCount){
    // Cek jumlah masukan user
    if(wordCount < 2){
        printf("Masukkan username yang ingin dilihat followers-nya\n"); 
        return;
    }

    // Cek apakah ada user yang login (Safety Check)
    if (currentUser == NULL) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    char targetUsername[256]; 
    wordToCString(buffer[1], targetUsername);
    User* target = getUserByUsername(&globalUsers, targetUsername);

    // Validasi User
    if (target == NULL) {
        printf("User '%s' tidak ditemukan di Groddit.\n", targetUsername);
        return;
    }

    char* targetID = target->userId;
    int indeksTarget = extractIDNumber(targetID)-1;

    // ambil array pengikut
    int daftarPengikut[100]; 
    int jumlahFollower = getFollowers(indeksTarget, daftarPengikut);

    if(jumlahFollower == 0){
        printf("%s belum punya followers, kasihan ya :(\n", targetUsername);
    }else {
        printf("Berikut adalah pengikut %s:\n", targetUsername);
        for (int i = 0; i < jumlahFollower; i++) {
            int indexUserLain = daftarPengikut[i];
            // Indeks -> User Asli
            User* u = &globalUsers.buffer[indexUserLain]; 
            printf("%d. %s\n", (i+1), u->username);
        }
    }
    printf("\n");
}

void handleFollowing(Word* buffer, int wordCount){
    // Cek jumlah masukan user
    if(wordCount < 2){
        printf("Masukkan username yang ingin dilihat following-nya\n"); 
        return;
    }

    // Cek apakah ada user yang login (Safety Check)
    if (currentUser == NULL) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }

    char targetUsername[256]; 
    wordToCString(buffer[1], targetUsername);
    User* target = getUserByUsername(&globalUsers, targetUsername);

    // Validasi User
    if (target == NULL) {
        printf("User '%s' tidak ditemukan di Groddit.\n", targetUsername);
        return;
    }

    char* targetID = target->userId;
    int indeksTarget = extractIDNumber(targetID)-1;

    // ambil array pengikut
    int daftarMengikuti[100]; 
    int jumlahFollowing = getFollowing(indeksTarget, daftarMengikuti);

    if(jumlahFollowing == 0){
        printf("%s belum mengikuti siapapun\n", targetUsername);
    }else {
        printf("%s mengikuti:\n", targetUsername);
        for (int i = 0; i < jumlahFollowing; i++) {
            int indexUserLain = daftarMengikuti[i];
            // Indeks -> User Asli
            User* u = &globalUsers.buffer[indexUserLain];            
            printf("%d. %s\n", (i+1), u->username);
        }
    }
    printf("\n");
}

void handleFollow(Word* buffer, int wordCount){
    // Cek jumlah masukan user
    if(wordCount < 2){
        printf("Masukkan username yang ingin di-follow\n"); 
        return;
    }

    // Cek apakah ada user yang login (Safety Check)
    if (currentUser == NULL) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }
    char targetUsername[256]; 

    wordToCString(buffer[1], targetUsername);
    User* target = getUserByUsername(&globalUsers, targetUsername);

    // Validasi User
    if (target == NULL) {
        printf("User '%s' tidak ditemukan di Groddit.\n", targetUsername);
        return;
    }

    char* targetID = target->userId;
    char* authorID = currentUser->userId;

    // Cek Self-Follow
    if(strCompareSensitive(targetID, authorID)){
        printf("Tidak dapat follow diri sendiri.\n"); 
        return;
    }

    // Ambil Indeks Angka
    int indeksTarget = extractIDNumber(targetID)-1;
    int indeksAuthor = extractIDNumber(authorID)-1;

    // Logika Graph
    if(isFollowing(indeksAuthor, indeksTarget)){
        printf("Kamu sudah follow akun ini.\n"); 
    } else {
        addEdge(indeksAuthor, indeksTarget);
        currentUser->followingCount++;
        target->followersCount++;
        printf("Berhasil follow %s\n", targetUsername);
    }
    printf("\n");
}

void handleUnfollow(Word* buffer, int wordCount){
    // Cek jumlah masukan user
    if(wordCount < 2){
        printf("Masukkan username yang ingin di-unfollow\n"); 
        return;
    }

    // Cek apakah ada user yang login (Safety Check)
    if (currentUser == NULL) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        return;
    }
    char targetUsername[256]; 

    wordToCString(buffer[1], targetUsername);
    User* target = getUserByUsername(&globalUsers, targetUsername);

    // Validasi User
    if (target == NULL) {
        printf("User '%s' tidak ditemukan di Groddit.\n", targetUsername);
        return;
    }

    char* targetID = target->userId;
    char* authorID = currentUser->userId;

    // Cek Self-Follow
    if(strCompareSensitive(targetID, authorID)){
        printf("Tidak dapat unfollow diri sendiri.\n"); 
        return;
    }

    // Ambil Indeks Angka
    int indeksTarget = extractIDNumber(targetID)-1;
    int indeksAuthor = extractIDNumber(authorID)-1;

    // Logika Graph
    if(!isFollowing(indeksAuthor, indeksTarget)){
        printf("Kamu belum follow akun ini.\n"); 
    } else {
        removeEdge(indeksAuthor, indeksTarget);
        currentUser->followingCount--;
        target->followersCount--;
        printf("Berhasil unfollow %s\n", targetUsername);
    }
    printf("\n");
}