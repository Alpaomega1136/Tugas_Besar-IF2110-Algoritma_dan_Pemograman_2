#ifndef __STRING_H__
#define __STRING_H__
#include "adt/boolean.h"
#include "adt/mesin/mesinkata.h"

/*
 * Membandingkan sebuah Word (dari mesinkata) dengan C-string (char*)
 */
boolean WordStrCompare(Word str1, char str2[]);

/*
 * Mengubah Word menjadi C-string (diakhiri '\0')
 */
void WordToCString(Word w, char* cstring);

/*
 * Mengecek apakah sebuah Word adalah representasi integer (termasuk negatif)
 */
boolean IsInteger(Word w);

/*
 * Mengubah sebuah Word (yang sudah divalidasi IsInteger) menjadi int
 * Parameter 'number' diabaikan agar sesuai header,
 * karena tidak diperlukan untuk konversi.
 */
int WordToInteger(Word w, int number);

/*
 * Membandingkan dua buah C-string (char*)
 * Pengganti untuk strcmp()
 */
boolean StrCompare(char str1 [], char str2[]);

/*
 * Menggabungkan dua string C (path) dengan pemisah '/'
 * (Asumsi 'dest' punya cukup memori)
 */
void ConCatPath(char* dest, char* path1, char* path2);

#endif