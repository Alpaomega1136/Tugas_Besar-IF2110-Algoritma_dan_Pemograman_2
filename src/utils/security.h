#ifndef __SECURITY_H__
#define __SECURITY_H__

#include <stdio.h>
#include <stdlib.h>
#include "adt/boolean.h"
#include "utils/string.h"
// Include ListUser untuk akses data pengguna saat migrasi
#include "adt/data/user/list-user.h"

// --- KONFIGURASI GLOBAL TERPISAH ---
extern boolean isHashingEnabled;
extern boolean isEncryptionEnabled;

#define MAX_PASSWORD_LEN 50

/* * Mengatur status Hashing.
 * Jika status = true: Mengaktifkan hashing dan mengubah SEMUA password user yang ada di list menjadi hash.
 * Jika status = false: Menolak permintaan (karena hashing tidak bisa dimatikan setelah aktif).
 */
void setHashing(boolean status, ListUser *l);

/* Mengatur status Enkripsi File (Bisa ON/OFF) */
void setEncryption(boolean status);

/* * Menghasilkan hash dari password.
 * Jika isHashingEnabled = true, buffer akan berisi hash.
 * Jika isHashingEnabled = false, buffer akan berisi plain text password (copy).
 */
void hashPassword(char* password, char* buffer);

/*
 * Memverifikasi password inputan dengan password yang tersimpan.
 * Otomatis mengecek apakah hashing aktif atau tidak.
 */
boolean verifyPassword(char* inputPassword, char* storedPassword);

/* Enkripsi/Dekripsi File (XOR) */
void encryptDecryptFile(char* sourcePath, char* destPath);

/* [LOAD] Membaca file "security.conf" */
void loadSecurityConfig(char* folderPath);

/* [SAVE] Menulis status saat ini ke "security.conf" */
void writeSecurityConfig(char* folderPath);

#endif