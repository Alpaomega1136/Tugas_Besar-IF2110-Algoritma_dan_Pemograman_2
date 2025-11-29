#include "security.h"

boolean isHashingEnabled = false;
boolean isEncryptionEnabled = false;

static const char* KEY = "GRODDIT_SECRET_2025"; 

void setHashing(boolean status) {
    isHashingEnabled = status;
}

void setEncryption(boolean status) {
    isEncryptionEnabled = status;
}

void hashPassword(char* password, char* buffer) {
    if (!isHashingEnabled) {
        strCopy(buffer, password);
        return;
    }

    // Algoritma Hash Sederhana
    unsigned long hash = 5381;
    int c;
    int i = 0;
    while ((c = password[i++])) {
        hash = ((hash << 5) + hash) + c; 
    }
    
    sprintf(buffer, "%lX", hash); 
}

void encryptDecryptFile(char* sourcePath, char* destPath) {
    // Fungsi ini dipanggil manual, jadi kita tidak cek isEncryptionEnabled di sini
    // agar fleksibel digunakan oleh database.c
    
    FILE *src = fopen(sourcePath, "rb");
    if (src == NULL) return;

    fseek(src, 0, SEEK_END);
    long fsize = ftell(src);
    fseek(src, 0, SEEK_SET);

    char *string = (char*) malloc(fsize + 1);
    if (string == NULL) { fclose(src); return; }
    
    fread(string, 1, fsize, src);
    fclose(src);

    string[fsize] = 0;

    int keyLen = 0;
    while(KEY[keyLen] != '\0') keyLen++;

    for (long i = 0; i < fsize; i++) {
        string[i] = string[i] ^ KEY[i % keyLen];
    }

    FILE *dest = fopen(destPath, "wb");
    if (dest != NULL) {
        fwrite(string, 1, fsize, dest);
        fclose(dest);
    }
    free(string);
}

void writeSecurityConfig(char* folderPath) {
    char filePath[300];
    conCatPath(filePath, folderPath, "security.conf");

    // Jika keduanya mati, hapus file config agar folder dianggap "bersih"
    if (!isHashingEnabled && !isEncryptionEnabled) {
        remove(filePath);
        return;
    }

    FILE *f = fopen(filePath, "w");
    if (f != NULL) {
        // Tulis konfigurasi yang aktif ke file
        if (isEncryptionEnabled) fprintf(f, "ENCRYPTION ");
        if (isHashingEnabled) fprintf(f, "HASHING ");
        fclose(f);
    }
}

void loadSecurityConfig(char* folderPath) {
    char filePath[300];
    conCatPath(filePath, folderPath, "security.conf");

    // Default mati semua sebelum baca file
    isHashingEnabled = false;
    isEncryptionEnabled = false;

    FILE *f = fopen(filePath, "r");
    if (f != NULL) {
        char buffer[100];
        // Baca isi file (misal: "ENCRYPTION HASHING ")
        if (fgets(buffer, sizeof(buffer), f) != NULL) {
            // Cek substring manual (karena strstr ada di <string.h>)
            // Kita pakai loop sederhana atau asumsi format
            
            // Cek HASHING
            int i = 0;
            while (buffer[i] != '\0') {
                if (buffer[i] == 'H' && buffer[i+1] == 'A' && buffer[i+2] == 'S') {
                    isHashingEnabled = true;
                }
                if (buffer[i] == 'E' && buffer[i+1] == 'N' && buffer[i+2] == 'C') {
                    isEncryptionEnabled = true;
                }
                i++;
            }
        }
        fclose(f);
    }
}