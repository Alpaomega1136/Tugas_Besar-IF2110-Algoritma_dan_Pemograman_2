#include <stdio.h>
#include <time.h>
#include "pengguna.h"

void formatCurrentTime(char* dest){
    time_t now = time(NULL);
    struct tm* timeInfo = localtime(&now);

    int year = timeInfo->tm_year + 1900; // Tahun dimulai dari 1900
    int month = timeInfo->tm_mon + 1;    // Bulan dimulai dari 0
    int day = timeInfo->tm_mday;
    int hour = timeInfo->tm_hour;
    int minute = timeInfo->tm_min;
    int second = timeInfo->tm_sec;

    // Menyusun dest
    dest[0] = (year / 1000) + '0'; // tahun ribuan
    dest[1] = (year / 100) % 10 + '0'; // tahun ratusan
    dest[2] = (year / 10) % 10 + '0'; // tahun puluhan
    dest[3] = (year % 10) + '0'; // tahun satuan
    dest[4] = '-';
    dest[5] = (month / 10) + '0'; // bulan puluhan
    dest[6] = (month % 10) + '0'; // bulan satuan
    dest[7] = '-';
    dest[8] = (day / 10) + '0'; // harian puluhan
    dest[9] = (day % 10) + '0'; // harian satuan
    dest[10] = '-';
    dest[11] = (hour / 10) + '0'; // jam puluhan
    dest[12] = (hour % 10) + '0'; // jam satuan
    dest[13] = '-';
    dest[14] = (minute / 10) + '0'; // menit puluhan
    dest[15] = (minute % 10) + '0'; // menit satuan
    dest[16] = '-';
    dest[17] = (second / 10) + '0'; // detik puluhan
    dest[18] = (second % 10) + '0'; // detik satuan
    dest[19] = '\0';
}

void generateUserId(char* dest, int index){

    // Index tidak valid di-handle pada bagian register

    // USERXXXXX
    dest[0] = 'U';
    dest[1] = 'S';
    dest[2] = 'E';
    dest[3] = 'R';
    dest[4] = (index / 10000) + '0';
    dest[5] = ((index / 1000) % 10) + '0';
    dest[6] = ((index / 100) % 10) + '0';
    dest[7] = ((index / 10) % 10) + '0';
    dest[8] = (index % 10) + '0';
    dest[9] = '\0';

}

void registerUser(ListUser *l, LoginState *loginState){
    // Validasi apakah sudah login atau belum
    if(loginState->isLoggedIn == true){
        printf(COLOR_RED "Anda tidak dapat melakukan registrasi karena telah login sebagai %s\n" COLOR_RESET, loginState->currentUsername);
        return;
    }

    char username[256];
    char password[21];

    printf(COLOR_YELLOW "Masukkan username: \n" COLOR_RESET);

    STARTWORD();

    // Maksimal 255 karakter (username) dan tidak boleh kosong
    while(currentWord.Length > 255 || EndWord){
        if(EndWord){
            printf(COLOR_RED "Error: Username tidak boleh kosong\n" COLOR_RESET);
        } else {
            printf(COLOR_RED "Error: Username terlalu panjang (maksimal 255 karakter), silahkan coba ulangi.\n" COLOR_RESET);
        }
        printf(COLOR_YELLOW "Masukkan username: \n" COLOR_RESET);
        STARTWORD();
    }

    wordToCString(currentWord, username);

    // Mengecek apakah username sudah ada atau belum
    if(searchUserUsername(*l, username) != -1){
        printf(COLOR_RED "Maaf, username %s sudah terdaftar :(. Harap pilih username yang lain\n" COLOR_RESET, username);
        return;
    }

    // Input password
    printf(COLOR_YELLOW "Masukkan kata sandi: \n" COLOR_RESET);
    STARTWORD();

    // Maksimal 20 karakter (password), minimal 8 karakter, dan tidak boleh kosong
    while(currentWord.Length > 20 || currentWord.Length < 8 || EndWord){
        if(currentWord.Length > 20){
            printf(COLOR_RED "Error: Password terlalu panjang (maksimal 20 karakter), silahkan coba ulangi.\n" COLOR_RESET);
        } else if(currentWord.Length < 8){
            printf(COLOR_RED "Error: Password terlalu pendek (minimal 8 karakter), silahkan coba ulangi.\n" COLOR_RESET);
        } else {
            printf(COLOR_RED "Error: Password tidak boleh kosong\n" COLOR_RESET);
        }
        printf(COLOR_YELLOW "Masukkan kata sandi: \n" COLOR_RESET);
        STARTWORD();
    }

    wordToCString(currentWord, password);

    // Buat user baru
    User user;
    char userId[10];
    char createdAt[20];

    int index = NEFF(*l) + 1;
    if(index > 99999){
        printf(COLOR_RED "Error: Jumlah user telah mencapai batas maksimum (99999).\n" COLOR_RESET);
        return;
    }

    generateUserId(userId, index);
    formatCurrentTime(createdAt);
    createUser(&user, userId, username, password, 0, createdAt);
    insertLastUser(l, user);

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

void loginUser(ListUser l, LoginState *loginState){
    // Validasi apakah user sedang dalam keadaan login atau tidak
    if(loginState->isLoggedIn){
        printf(COLOR_RED "Anda sudah login sebagai %s\n" COLOR_RESET, loginState->currentUsername);
        return;
    }

    char username[256];
    char password[21];

    printf(COLOR_YELLOW "Masukkan username: \n" COLOR_RESET);

    STARTWORD();

    // Maksimal 255 karakter (username) dan tidak boleh kosong
    while(currentWord.Length > 255 || EndWord){
        if(EndWord){
            printf(COLOR_RED "Error: Username tidak boleh kosong\n" COLOR_RESET);
        } else {
            printf(COLOR_RED "Error: Username terlalu panjang (maksimal 255 karakter), silahkan coba ulangi.\n" COLOR_RESET);
        }
        printf(COLOR_YELLOW "Masukkan username: \n" COLOR_RESET);
        STARTWORD();
    }

    wordToCString(currentWord, username);

    // Mengecek apakah username telah terdaftar
    if(searchUserUsername(l, username) == -1){
        printf(COLOR_RED "Maaf, username %s belum terdaftar :(. Harap masukkan username yang sudah terdaftar\n" COLOR_RESET, username);
        return;
    }

    // Input password
    printf(COLOR_YELLOW "Masukkan kata sandi: \n" COLOR_RESET);
    STARTWORD();

    // Maksimal 20 karakter (password), minimal 8 karakter, dan tidak boleh kosong
    while(currentWord.Length > 20 || currentWord.Length < 8 || EndWord){
        if(currentWord.Length > 20){
            printf(COLOR_RED "Error: Password terlalu panjang (maksimal 20 karakter), silahkan coba ulangi.\n" COLOR_RESET);
        } else if(currentWord.Length < 8){
            printf(COLOR_RED "Error: Password terlalu pendek (minimal 8 karakter), silahkan coba ulangi.\n" COLOR_RESET);
        } else {
            printf(COLOR_RED "Error: Password tidak boleh kosong\n" COLOR_RESET);
        }
        printf(COLOR_YELLOW "Masukkan kata sandi: \n" COLOR_RESET);
        STARTWORD();
    }

    wordToCString(currentWord, password);

    char* pass = findPasswordByUsername(l, username);
    boolean passValid = (pass != NULL) && (strCompareSensitive(pass, password));

    if(passValid){
        printf(COLOR_GREEN "Login berhasil, selamat datang di Groddit!\n" COLOR_RESET);
        loginState->isLoggedIn = true;
        strCopy(loginState->currentUsername, username);
        return;
    } else {
        printf(COLOR_RED "Login gagal, password salah\n" COLOR_RESET);
        return;
    }
}

void logoutUser(ListUser *l, LoginState *loginState){
    if(!loginState->isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    } else {
        printf(COLOR_GREEN "Anda berhasil logout. Sampai jumpa di pertemuan berikutnya!\n" COLOR_RESET);
        loginState->isLoggedIn = false;
        loginState->currentUsername[0] = '\0';
        return;
    }
}

void quit(boolean *running){
    printf(COLOR_GREEN "Anda telah keluar dari program Groddit.\n" COLOR_RESET);
    *running = false;
}



