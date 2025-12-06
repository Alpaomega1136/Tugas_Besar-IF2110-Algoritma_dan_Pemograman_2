#include "mesinfile.h"

boolean EOP_FILE;
Word currentWordFile;
static FILE* fileStream; 
static char currentCharFile;

static void ADV_FILE() {
    int c = fgetc(fileStream); 

    if (c == EOF) {
        EOP_FILE = true;
        currentCharFile = '\0';
    } else {
        currentCharFile = (char)c;
    }
}

static void IgnoreBlanksFile() {
    // Skip newline/carriage return sisa baris sebelumnya
    while ((currentCharFile == '\r' || currentCharFile == '\n') && !EOP_FILE) {
        ADV_FILE();
    }
}

static void CopyWordFile() {
    int i = 0;
    currentWordFile.Length = 0;

    // Cek apakah kata dimulai dengan tanda kutip " (Quoted String)
    if (currentCharFile == '"' || currentCharFile == '\'') {
        char quote = currentCharFile;
        ADV_FILE(); // Lewati tanda kutip pembuka
        
        // Salin karakter sampai bertemu tanda kutip penutup "
        while (currentCharFile != quote && !EOP_FILE) {
            if (i < NMax) {
                currentWordFile.TabWord[i] = currentCharFile;
                i++;
            }
            ADV_FILE();
        }
        
        // Lewati tanda kutip penutup (jika tidak EOP)
        if (currentCharFile == quote) {
            ADV_FILE();
        }
        // Setelah kutip tutup, karakter berikutnya harusnya delimiter (koma atau newline)
        // Biarkan ADVWORD_FILE yang menangani delimiter tersebut nanti.
    } 
    else {
        // MODE BIASA: Salin sampai ketemu KOMA (,) atau NEWLINE
        while (currentCharFile != ',' && currentCharFile != '\n' && currentCharFile != '\r' && !EOP_FILE) {
            if (i < NMax) {
                currentWordFile.TabWord[i] = currentCharFile;
                i++;
            }
            ADV_FILE();
        }
    }
    
    currentWordFile.Length = i;
    currentWordFile.TabWord[i] = '\0';
}

void START_FILE(FILE* stream) {
    fileStream = stream;
    EOP_FILE = false;
    
    ADV_FILE(); 
    IgnoreBlanksFile(); // Skip newline kosong di awal jika ada
    
    if (EOP_FILE) {
        return;
    }
    
    // PENTING: Baca kata pertama segera setelah file dibuka
    CopyWordFile();
}

void ADVWORD_FILE() {
    if (EOP_FILE) {
        return;
    }

    if(currentCharFile == ','){
        ADV_FILE();
    }

    // Lewati delimiter (koma atau newline) dari pembacaan sebelumnya
    while (currentCharFile == '\n' || currentCharFile == '\r') {
        IgnoreBlanksFile();
    }

    // Jika setelah skip delimiter ternyata habis, set EOP dan keluar
    if (EOP_FILE) {
        return;
    }

    // Baca kata berikutnya
    CopyWordFile();
}

void ADVWORD_UNTIL_NEWLINE() {
    // Fungsi ini untuk kompatibilitas kolom terakhir yang tidak di-quote
    if (EOP_FILE) return;
    
    while ((currentCharFile == ',' || currentCharFile == '\n' || currentCharFile == '\r') && !EOP_FILE) {
        ADV_FILE();
    }

    int i = 0;
    currentWordFile.Length = 0;

    while (currentCharFile != '\n' && currentCharFile != '\r' && !EOP_FILE) {
        if (i < NMax) {
            currentWordFile.TabWord[i] = currentCharFile;
            i++;
        }
        ADV_FILE();
    }
    
    currentWordFile.Length = i;
    currentWordFile.TabWord[i] = '\0'; 
}