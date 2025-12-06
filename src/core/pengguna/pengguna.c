#include <stdio.h>
#include <time.h>
#include "pengguna.h"
#include "core/database.h"
#include "../search/search.h"

LoginState loginState;

void readLineWords(char* dest) {

    STARTWORD();
    if (EndWord) {
        return;
    }

    while (!EndWord) {
        wordToCString(currentWord, dest);
        ADVWORD();
    }
}

void formatCurrentTime(char* dest){
    time_t now = time(NULL);
    struct tm* timeInfo = localtime(&now);

    strftime(dest, 20, "%Y-%m-%d %H:%M:%S", timeInfo);
}

void generateUserId(char* dest, int index){

    // Index tidak valid di-handle pada bagian register

    // USERXXXXX
    dest[0] = 'U';
    dest[1] = 'S';
    dest[2] = 'E';
    dest[3] = 'R';
    dest[4] = (index / 100) + '0';
    dest[5] = ((index / 10) % 10) + '0';
    dest[6] = (index % 10) + '0';
    dest[7] = '\0';
}

void registerUser(ListUser *l, LoginState *loginState){
    // Validasi apakah sudah login atau belum
    if(loginState->isLoggedIn == true){
        printf(COLOR_RED "Anda tidak dapat melakukan registrasi karena telah login sebagai %s\n" COLOR_RESET, loginState->currentUsername);
        return;
    }

    char username[256];
    char password[21];

    /* Input username */
    while (true) {
        printf(COLOR_YELLOW "Masukkan username: (ketik 'quit' untuk berhenti)\n" COLOR_RESET);
        readLineWords(username);

        // stop memasukkan username 
        if(strCompare(username, "quit")){
            return;
        }

        // username tidak boleh kosong, maksimal 255 karakter, dan wajib unik
        if (strLen(username) == 0) {
            printf(COLOR_RED "Error: username tidak boleh kosong.\n" COLOR_RESET);
        } else if (strLen(username) > 255) {
            printf(COLOR_RED "Error: username terlalu panjang (maks 255).\n" COLOR_RESET);
        } else if (searchUserUsername(*l, username) != -1) {
            printf(COLOR_RED "Maaf, username %s sudah terdaftar :(. Harap pilih username yang lain.\n" COLOR_RESET, username);
        } else {
            break;
        }
    }

    /* Input password */
    while (true) {
        printf(COLOR_YELLOW "Masukkan password: \n" COLOR_RESET);
        readLineWords(password);

        // password tidak boleh kosong, minimal 8, dan maksimal 20 karakter
        if (strLen(password) == 0) {
            printf(COLOR_RED "Error: password tidak boleh kosong.\n" COLOR_RESET);
        } else if (strLen(password) < 8) {
            printf(COLOR_RED "Error: password terlalu pendek (min 8).\n" COLOR_RESET);
        } else if (strLen(password) > 20) {
            printf(COLOR_RED "Error: password terlalu panjang (maks 20).\n" COLOR_RESET);
        } else {
            break;
        }
    }

    // Buat user baru
    User user;
    char userId[8];
    char createdAt[20];

    int index = NEFF(*l) + 1;
    if(index > 999){
        printf(COLOR_RED "Error: Jumlah user telah mencapai batas maksimum (999).\n" COLOR_RESET);
        return;
    }

    // Penambahan program hashing password
    char finalPassword[MAX_PASSWORD_LEN]; 
    hashPassword(password, finalPassword); 
    
    // program pengguna.c sebelumnya:
    generateUserId(userId, index);
    formatCurrentTime(createdAt);
    createUser(&user, userId, username, finalPassword, 0, createdAt);
    insertLastUser(l, user);
    globalSocialGraph.userCount++;

    insertUserToTrie(username, userId);

    printf(COLOR_GREEN "Akun dengan username %s berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses " 
                       "fitur-fitur Groddit\n" COLOR_RESET, username);

}

void initLoginState(LoginState *loginState){
    loginState->isLoggedIn = false;
    loginState->currentUsername[0] = '\0';
}

boolean isLoggedIn(LoginState *loginState){
    return loginState->isLoggedIn;
}

char* getCurrentUser(LoginState *loginState){
    return loginState->currentUsername;
}

void loginUser(ListUser *l, LoginState *loginState){
    // Validasi apakah user sedang dalam keadaan login atau tidak
    if(loginState->isLoggedIn){
        printf(COLOR_RED "Anda sudah login sebagai %s\n" COLOR_RESET, loginState->currentUsername);
        return;
    }

    char username[256];
    char password[21];

    /* Input username */
    while (true) {
        printf(COLOR_YELLOW "Masukkan username: (ketik 'quit' untuk berhenti)\n" COLOR_RESET);
        readLineWords(username);

        // stop memasukkan username 
        if(strCompare(username, "quit")){
            return;
        }

        // username tidak boleh kosong, maksimal 255 karakter, dan wajib terdaftar
        if (strLen(username) == 0) {
            printf(COLOR_RED "Error: username tidak boleh kosong.\n" COLOR_RESET);
        } else if (strLen(username) > 255) {
            printf(COLOR_RED "Error: username terlalu panjang (maks 255).\n" COLOR_RESET);
        } else if (searchUserUsername(*l, username) == -1) {
            printf(COLOR_RED "Error: username '%s' belum terdaftar.\n" COLOR_RESET, username);
        } else {
            break;
        }
    }

    /* Input password */
    while (true) {
        printf(COLOR_YELLOW "Masukkan password: \n" COLOR_RESET);
        readLineWords(password);

        // password tidak boleh kosong, minimal 8, dan maksimal 20 karakter
        if (strLen(password) == 0) {
            printf(COLOR_RED "Error: password tidak boleh kosong.\n" COLOR_RESET);
        } else if (strLen(password) < 8) {
            printf(COLOR_RED "Error: password terlalu pendek (min 8).\n" COLOR_RESET);
        } else if (strLen(password) > 20) {
            printf(COLOR_RED "Error: password terlalu panjang (maks 20).\n" COLOR_RESET);
        } else {
            break;
        }
    }

    char* pass = findPasswordByUsername(l, username);

    // HASH INPUT UNTUK DIBANDINGKAN
    char inputHash[MAX_PASSWORD_LEN];
    hashPassword(password, inputHash);

    boolean passValid = (pass != NULL) && verifyPassword(password, pass);

    if(passValid){
        printf(COLOR_GREEN "Login berhasil, selamat datang di Groddit!\n" COLOR_RESET);
        loginState->isLoggedIn = true;
        strCopy(loginState->currentUsername, username);

        int idx = searchUserUsername(*l, username);
        if (idx != -1) {
            currentUser = &ELMT(*l, idx);
        }

        return;
    } else {
        printf(COLOR_RED "Login gagal, password salah\n" COLOR_RESET);
        return;
    }
}

void logoutUser(LoginState *loginState){
    if(!loginState->isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    } else {
        printf(COLOR_GREEN "Anda berhasil logout. Sampai jumpa di pertemuan berikutnya!\n" COLOR_RESET);
        loginState->isLoggedIn = false;
        loginState->currentUsername[0] = '\0';

        currentUser = NULL;

        return;
    }
}

void quit(boolean *running){
    printf(COLOR_GREEN "Anda telah keluar dari program Groddit.\n" COLOR_RESET);
    *running = false;
}



