#include <stdio.h>
#include "mesinkata.h"
#include "mesinkarakter.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks() {
    /* Mengabaikan satu atau beberapa BLANK atau \n*/
    while ((currentChar == BLANK || currentChar == '\n') && currentChar != MARK) {
        ADV();
    }
}

void STARTWORD() {
    START();
    IgnoreBlanks();
    if (currentChar == MARK) {
        EndWord = true;
    } else {
        EndWord = false;
        CopyWord();
    }
}

void ADVWORD() {
    IgnoreBlanks();
    if (currentChar == MARK) {
        EndWord = true;
    } else {
        CopyWord();
    }
}

void CopyWord() {
    int i = 0;
    while ((currentChar != MARK) && (currentChar != BLANK) && (currentChar != '\n')) {
        if (i < NMax) {
            currentWord.TabWord[i] = currentChar;
            i++;
        }
        currentWord.TabWord[i] = '\0';
        ADV(); // lanjut membaca meskipun sudah mencapai NMax
    }
    currentWord.Length = i;
}
