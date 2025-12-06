#include "security.h"

boolean isHashingEnabled = false;
boolean isEncryptionEnabled = false;

static const char* KEY = "GRODDIT_SECRET_2025"; 

static void internalHash(char* str, char* buffer) {
    unsigned long hash = 5381;
    int c;
    int i = 0;
    while ((c = str[i++])) {
        hash = ((hash << 5) + hash) + c; // Fungsi hash 
    }
    sprintf(buffer, "%lX", hash); // Convert ke Hex String
}

void setHashing(boolean status, ListUser *l) {
    // KASUS ingin mematikan hashing (DITOLAK)
    if (status == false) {
        return;
    }

    // KASUS ingin menyalakan hashing
    if (status == true) {
        if (isHashingEnabled) {
            return; // Sudah aktif, tidak perlu migrasi ulang
        }

        // Migrasi: Ubah semua password plain text user saat ini menjadi hash
        printf("Mengaktifkan Hashing... \nMelakukan migrasi data pengguna...\n");
        
        for (int i = 0; i < NEFF(*l); i++) {
            User *u = &ELMT(*l, i);
            char oldPass[255];
            char newHash[255];

            // Ambil password lama (plain text)
            strCopy(oldPass, USER_PASSWORD(u));
            internalHash(oldPass, newHash);
            setUserPassword(u, newHash); // masukkan password hash
        }

        isHashingEnabled = true;
    }
}

void setEncryption(boolean status) {
    isEncryptionEnabled = status;
}

void hashPassword(char* password, char* buffer) {
    // Jika hashing aktif, lakukan hash. Jika tidak, salin saja.
    if (isHashingEnabled) {
        internalHash(password, buffer);
    } else {
        strCopy(buffer, password);
    }
}

boolean verifyPassword(char* inputPassword, char* storedPassword) {
    char processedInput[255];
    hashPassword(inputPassword, processedInput);
    // Bandingkan
    return strCompareSensitive(processedInput, storedPassword);
}

void encryptDecryptFile(char* sourcePath, char* destPath) {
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

    int keyLen = strLen((char*)KEY);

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
        if (isHashingEnabled) fprintf(f, "HASHING ");
        if (isEncryptionEnabled) fprintf(f, "ENCRYPTION ");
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
        if (fgets(buffer, sizeof(buffer), f) != NULL) {
            int len = strLen(buffer);
            
            // Cek substring manual HASHING
            for(int i = 0; i < len - 6; i++){
                if(buffer[i] == 'H' && buffer[i+1] == 'A' && buffer[i+2] == 'S' && 
                   buffer[i+3] == 'H' && buffer[i+4] == 'I' && buffer[i+5] == 'N' && buffer[i+6] == 'G'){
                    isHashingEnabled = true;
                }
            }

            // Cek substring manual ENCRYPTION
            for(int i = 0; i < len - 9; i++){
                if(buffer[i] == 'E' && buffer[i+1] == 'N' && buffer[i+2] == 'C' && 
                   buffer[i+3] == 'R' && buffer[i+4] == 'Y' && buffer[i+5] == 'P' && 
                   buffer[i+6] == 'T' && buffer[i+7] == 'I' && buffer[i+8] == 'O' && buffer[i+9] == 'N'){
                    isEncryptionEnabled = true;
                }
            }
        }
        fclose(f);
    }
}