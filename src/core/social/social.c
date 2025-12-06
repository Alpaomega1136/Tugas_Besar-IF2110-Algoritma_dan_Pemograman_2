#include "social.h"

void handleFollower(Word* buffer, int wordCount){
    delay(1000);
    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        return;
    }

    if(wordCount != 2){
        printf(COLOR_RED "Perintah salah. Gunakan: FOLLOWERS [USERNAME]\n" COLOR_RESET);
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
        printf(COLOR_RED "%s belum punya followers, kasihan ya :(\n" COLOR_RESET, targetUsername);
    } else {
        printf(COLOR_BLUE "Berikut adalah pengikut %s:\n" COLOR_RESET, targetUsername);
        for (int i = 0; i < jumlahFollower; i++) {
            int indexUserLain = daftarPengikut[i];
            User* u = &globalUsers.buffer[indexUserLain]; 
            printf(COLOR_CYAN "%d. %s\n" COLOR_RESET, (i+1), u->username);
        }
    }
}

void handleFollowing(Word* buffer, int wordCount){
    delay(1000);
    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        return;
    }

    if(wordCount != 2){
        printf(COLOR_RED "Perintah salah. Gunakan: FOLLOWING [USERNAME]\n" COLOR_RESET);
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
        printf(COLOR_RED "%s belum mengikuti siapapun\n" COLOR_RESET, targetUsername);
    } else {
        printf(COLOR_BLUE "%s mengikuti:\n" COLOR_RESET, targetUsername);
        for (int i = 0; i < jumlahFollowing; i++) {
            int indexUserLain = daftarMengikuti[i];
            User* u = &globalUsers.buffer[indexUserLain];            
            printf(COLOR_CYAN "%d. %s\n" COLOR_RESET, (i+1), u->username);
        }
    }
}

void handleFollow(Word* buffer, int wordCount){
    delay(1000);
    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        return;
    }

    if(wordCount != 2){
        printf(COLOR_RED "Perintah salah. Gunakan: FOLLOW [USERNAME]\n" COLOR_RESET);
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
        printf(COLOR_RED "Mohon maaf, Anda tidak dapat follow diri sendiri.\n" COLOR_RESET); 
        return;
    }

    int indeksTarget = extractIDNumber(target->userId) - 1;
    int indeksAuthor = extractIDNumber(currentUser->userId) - 1;

    if(isFollowing(indeksAuthor, indeksTarget)){
        printf(COLOR_RED "Anda sudah mengikuti %s.\n" COLOR_RESET, targetUsername); 
    } else {
        addEdge(indeksAuthor, indeksTarget);
        incrementFollowingCount(currentUser);
        incrementFollowersCount(target);
        printf(COLOR_GREEN "Anda berhasil mengikuti %s.\n" COLOR_RESET, targetUsername);
    }
}

void handleUnfollow(Word* buffer, int wordCount){
    delay(1000);
    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        return;
    }

    if(wordCount != 2){
        printf(COLOR_RED "Perintah salah. Gunakan: UNFOLLOW [USERNAME]\n" COLOR_RESET);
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
        printf(COLOR_RED "Mohon maaf, Anda tidak dapat unfollow diri sendiri.\n" COLOR_RESET); 
        return;
    }

    int indeksTarget = extractIDNumber(target->userId) - 1;
    int indeksAuthor = extractIDNumber(currentUser->userId) - 1;

    if(!isFollowing(indeksAuthor, indeksTarget)){
        printf(COLOR_RED "Anda belum mengikuti %s.\n" COLOR_RESET, targetUsername); 
    } else {
        removeEdge(indeksAuthor, indeksTarget);
        decrementFollowingCount(currentUser);
        decrementFollowersCount(target);
        printf(COLOR_GREEN "Anda berhasil berhenti mengikuti %s.\n" COLOR_RESET, targetUsername);
    }
}