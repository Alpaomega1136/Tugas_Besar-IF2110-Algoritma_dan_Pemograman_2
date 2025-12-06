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

boolean isWordEqual(Word w1, Word w2)
{
    if (w1.Length != w2.Length)
    {
        return false;
    }
    for (int i = 0; i < w1.Length; i++)
    {
        if (w1.TabWord[i] != w2.TabWord[i])
        {
            return false;
        }
    }
    return true;
}

Word stringToWord(char *str)
{
    Word w;
    int i = 0;
    while (str[i] != '\0' && i < NMax)
    {
        w.TabWord[i] = str[i];
        i++;
    }
    w.Length = i;
    return w;
}
