/* File: src/utils/security.h */
#ifndef __SECURITY_H__
#define __SECURITY_H__

#include <stdio.h>
#include <stdlib.h>
#include "adt/boolean.h"
#include "utils/string.h"

// --- KONFIGURASI GLOBAL TERPISAH ---
extern boolean isHashingEnabled;
extern boolean isEncryptionEnabled;

#define MAX_PASSWORD_LEN 50

// Mengatur status masing-masing fitur
void setHashing(boolean status);
void setEncryption(boolean status);

// Hashing Password (Cek isHashingEnabled)
void hashPassword(char* password, char* buffer);

// Enkripsi/Dekripsi File (Cek isEncryptionEnabled)
void encryptDecryptFile(char* sourcePath, char* destPath);

// [LOAD] Membaca file "security.conf" dan mengatur status global
void loadSecurityConfig(char* folderPath);

// [SAVE] Menulis status saat ini ke "security.conf"
void writeSecurityConfig(char* folderPath);

#endif