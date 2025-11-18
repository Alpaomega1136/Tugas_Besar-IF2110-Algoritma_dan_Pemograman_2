#include "mesinfile.h"

boolean EOP_FILE;
Word currentWordFile;
static FILE* fileStream; 
static char currentCharFile;

static void ADV_FILE() {
    int c = fgetc(fileStream); 

    if (c == EOF) {
        EOP_FILE = true;
    } else {
        currentCharFile = (char)c;
    }
}

static void IgnoreBlanksFile() {
    while (currentCharFile == '\n') {
        ADV_FILE();
    }
}

static void CopyWordFile() {
    int i = 0;
    currentWordFile.Length = 0;

    // Berhenti di ',' (koma) atau '\n' (newline)
    while (currentCharFile != ',' && currentCharFile != '\n' && !EOP_FILE) {
        if (i < NMax) {
            currentWordFile.TabWord[i] = currentCharFile;
            i++;
        }
        ADV_FILE();
    }
    currentWordFile.Length = i;
}

void START_FILE(FILE* stream) {
    fileStream = stream;
    EOP_FILE = false;
    
    ADV_FILE(); 
    IgnoreBlanksFile(); 
    
    if (currentCharFile == ',' || currentCharFile == '\n') {
        EOP_FILE = true; 
    } else {
        CopyWordFile();
    }
}

void ADVWORD_FILE() {
    if (EOP_FILE) {
        return;
    }

    if (currentCharFile == ',') {
        ADV_FILE(); 
        CopyWordFile();
    } else if (currentCharFile == '\n') {
        ADV_FILE(); 
        CopyWordFile();
    }
}

void ADVWORD_UNTIL_NEWLINE() {
    if (EOP_FILE) return;
    if (currentCharFile == ',') {
        ADV_FILE();
    }

    int i = 0;
    currentWordFile.Length = 0;

    while (currentCharFile != '\n' && !EOP_FILE) {
        if (i < NMax) {
            currentWordFile.TabWord[i] = currentCharFile;
            i++;
        }
        ADV_FILE();
    }
    
    currentWordFile.Length = i;
    currentWordFile.TabWord[i] = '\0'; 
}