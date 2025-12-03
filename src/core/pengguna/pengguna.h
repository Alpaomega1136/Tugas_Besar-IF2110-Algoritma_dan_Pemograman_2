#ifndef PENGGUNA_H
#define PENGGUNA_H

#include "adt/data/user/list-user.h"
#include "adt/mesin/mesinkata.h"
#include "adt/boolean.h"
#include "utils/string.h"
#include "utils/TextUserInterface.h"
#include "utils/security.h"

// Struct untuk login (mengetahui apakah sudah login atau belum dan menyimpan current user username)
typedef struct
{
    boolean isLoggedIn;
    char currentUsername[256];
} LoginState;

extern LoginState loginState;

/*
 * Menerima input hingga ada titik koma(;) dan menyalinnya ke dest (mengabaikan /n dan spasi)
 */
void readLineWords(char* dest);

/*
 * Mengonversi waktu saat ini ke format "YYYY-MM-DD HH:MM:SS"
 * I.S. : dest sembarang
 * F.S. : dest berisi string waktu dalam format "YYYY-MM-DD HH:MM:SS"
 */
void formatCurrentTime(char* dest);

/*
 * Membuat ID user dengan format "USERXXXXX" (maksimal 9 karakter)
 * I.S. : dest sembarang, index >= 1 dan <= 99999
 * F.S. : dest berisi ID user dengan format "USERXXXXX"
 */
void generateUserId(char* dest, int index);

/* 
 * I.S. : List user mungkin kosong atau telah terisi user-user sebelumnya 
 * F.S. : Fungsi akan meminta input username dan password dari pengguna melalui terminal.
          Jika username belum pernah terdaftar di list,
          maka data user baru akan ditambahkan ke dalam list.
          Jika username sudah terdaftar, maka program akan menolak registrasi
          dan menampilkan pesan bahwa username telah digunakan. 
          Jika user telah login, akan ditampilkan pesan user sudah login dengan username tertentu      
*/
void registerUser(ListUser *l, LoginState *loginState);

/*
 * I.S. : loginState sembarang
 * F.S. : loginState diinisialisasi dengan isLoggedIn = false dan currentUser = NULL
 */
void initLoginState(LoginState *loginState);

/* Mengembalikan true jika user sedang login, false jika tidak */
boolean isLoggedIn(LoginState *loginState);

// Mengembalikan username yang sedang login, jika tidak ada username dikosongkan
char* getCurrentUser(LoginState *loginState);

/*
 * I.S. : List user terdefinisi dan mungkin kosong atau telah terisi user-user sebelumnya.
          Program dalam keadaan user belum atau telah login.
 * F.S. : Fungsi akan meminta input username dan password dari pengguna melalui terminal.
          Jika username dan password cocok dengan salah satu user di list, maka user berhasil login.
          Jika tidak cocok, program akan menampilkan pesan bahwa login gagal. 
          Jika user telah login, program akan menampilkan pesan bahwa user telah login.
 */
void loginUser(ListUser *l, LoginState *loginState);

/*
 * I.S. : Program dalam keadaan user sudah ataupun belum login.
 * F.S. : Jika user sudah login, program akan menampilkan pesan sukses logout.
          Jika user belum login, program akan menampilkan pesan user belum login.
 */
void logoutUser(LoginState *loginState);

/*
 * I.S. : program berjalan (running)
 * F.S. : Mengeluarkan pesan keluar dan program berhenti (!running)
 */
void quit(boolean *running);

#endif

