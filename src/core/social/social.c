#include "social.h"

void handleFollower(Word* buffer, int wordCount){
    if(wordCount < 2){
        printf("Masukkan username yang ingin dilihat followers-nya\n"); 
        return;
    }

    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        return;
    }

    char targetUsername[256]; 
    wordToCString(buffer[1], targetUsername);
    
    // Mencari user target
    User* target = getUserByUsername(&globalUsers, targetUsername);

    if (target == NULL) {
        printf(COLOR_RED "User '%s' tidak ditemukan di Groddit.\n" COLOR_RESET, targetUsername);
        return;
    }

    int indeksTarget = extractIDNumber(target->userId) - 1;
    int daftarPengikut[MAX_USERS]; 
    int jumlahFollower = getFollowers(indeksTarget, daftarPengikut);

    if(jumlahFollower == 0){
        printf("%s belum punya followers, kasihan ya :(\n", targetUsername);
    } else {
        printf("Berikut adalah pengikut %s:\n", targetUsername);
        for (int i = 0; i < jumlahFollower; i++) {
            int indexUserLain = daftarPengikut[i];
            User* u = &globalUsers.buffer[indexUserLain]; 
            printf("%d. %s\n", (i+1), u->username);
        }
    }
    printf("\n");
}

void handleFollowing(Word* buffer, int wordCount){
    if(wordCount < 2){
        printf("Masukkan username yang ingin dilihat following-nya\n"); 
        return;
    }

    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        return;
    }

    char targetUsername[256]; 
    wordToCString(buffer[1], targetUsername);
    User* target = getUserByUsername(&globalUsers, targetUsername);

    if (target == NULL) {
        printf(COLOR_RED "User '%s' tidak ditemukan di Groddit.\n" COLOR_RESET, targetUsername);
        return;
    }

    int indeksTarget = extractIDNumber(target->userId) - 1;
    int daftarMengikuti[MAX_USERS]; 
    int jumlahFollowing = getFollowing(indeksTarget, daftarMengikuti);

    if(jumlahFollowing == 0){
        printf("%s belum mengikuti siapapun\n", targetUsername);
    } else {
        printf("%s mengikuti:\n", targetUsername);
        for (int i = 0; i < jumlahFollowing; i++) {
            int indexUserLain = daftarMengikuti[i];
            User* u = &globalUsers.buffer[indexUserLain];            
            printf("%d. %s\n", (i+1), u->username);
        }
    }
    printf("\n");
}

void handleFollow(Word* buffer, int wordCount){
    if(wordCount < 2){
        printf("Masukkan username yang ingin di-follow\n"); 
        return;
    }

    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        return;
    }
    
    char targetUsername[256]; 
    wordToCString(buffer[1], targetUsername);
    User* target = getUserByUsername(&globalUsers, targetUsername);

    if (target == NULL) {
        printf(COLOR_RED "User '%s' tidak ditemukan di Groddit.\n" COLOR_RESET, targetUsername);
        return;
    }

    // Gunakan pointer currentUser global secara langsung
    if(strCompareSensitive(target->userId, currentUser->userId)){
        printf(COLOR_RED "Tidak dapat follow diri sendiri.\n" COLOR_RESET); 
        return;
    }

    int indeksTarget = extractIDNumber(target->userId) - 1;
    int indeksAuthor = extractIDNumber(currentUser->userId) - 1;

    if(isFollowing(indeksAuthor, indeksTarget)){
        printf(COLOR_RED "Kamu sudah follow akun ini.\n" COLOR_RESET); 
    } else {
        addEdge(indeksAuthor, indeksTarget);
        incrementFollowingCount(currentUser);
        incrementFollowersCount(target);
        printf(COLOR_GREEN "Berhasil follow %s\n" COLOR_RESET, targetUsername);
    }
    printf("\n");
}

void handleUnfollow(Word* buffer, int wordCount){
    if(wordCount < 2){
        printf("Masukkan username yang ingin di-unfollow\n"); 
        return;
    }

    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        return;
    }
    
    char targetUsername[256]; 
    wordToCString(buffer[1], targetUsername);
    User* target = getUserByUsername(&globalUsers, targetUsername);

    if (target == NULL) {
        printf(COLOR_RED "User '%s' tidak ditemukan di Groddit.\n" COLOR_RESET, targetUsername);
        return;
    }

    if(strCompareSensitive(target->userId, currentUser->userId)){
        printf(COLOR_RED "Tidak dapat unfollow diri sendiri.\n" COLOR_RESET); 
        return;
    }

    int indeksTarget = extractIDNumber(target->userId) - 1;
    int indeksAuthor = extractIDNumber(currentUser->userId) - 1;

    if(!isFollowing(indeksAuthor, indeksTarget)){
        printf(COLOR_RED "Kamu belum follow akun ini.\n" COLOR_RESET); 
    } else {
        removeEdge(indeksAuthor, indeksTarget);
        decrementFollowingCount(currentUser);
        decrementFollowersCount(target);
        printf(COLOR_GREEN "Berhasil unfollow %s\n" COLOR_RESET, targetUsername);
    }
    printf("\n");
}