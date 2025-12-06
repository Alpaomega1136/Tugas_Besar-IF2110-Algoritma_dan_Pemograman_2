#ifndef __STRING_H__
#define __STRING_H__
#include <stdlib.h>
#include <stdio.h>
#include "adt/boolean.h"
#include "adt/mesin/mesinkata.h"
#include "TextUserInterface.h"

/*
 * Mengubah satu karakter menjadi huruf kecil (jika huruf besar)
 */
char toLowerChar(char c);

/*
 * Mengembalikan string baru dalam huruf kecil tanpa mengubah string asli
 * Caller bertanggung jawab untuk membebaskan memori hasil return
 */
char* toLowerStr(char* str);

/*
 * Membandingkan sebuah Word (dari mesinkata) dengan C-string (char*)
 */
boolean wordStrCompare(Word str1, char str2[]);

/*
 * Mengubah Word menjadi C-string (diakhiri '\0')
 */
void wordToCString(Word w, char* cstring);

/*
 * Melakukan copy string (tidak ada batasan)
 */
void strCopy(char* dest, char* src);

/*
 * Melakukan copy string dengan memiliki batas maksimal karakter
 */
void strCopyWithLimit(char* dest, char* src, int maxChar);

/*
 * Mengecek apakah sebuah Word adalah representasi integer (termasuk negatif)
 */
boolean isInteger(Word w);

/*
 * Mengubah sebuah Word (yang sudah divalidasi IsInteger) menjadi int
 * Parameter 'number' diabaikan agar sesuai header,
 * karena tidak diperlukan untuk konversi.
 */
int wordToInteger(Word w, int number);

/*
 * Membandingkan dua buah C-string (char*) sensitive
 * Pengganti untuk strcmp()
 */
boolean strCompareSensitive(char str1 [], char str2[]);

/*
 * Membandingkan dua buah C-string (char*) (case-insensitive)
 * Pengganti untuk strcmp()
 */
boolean strCompare(char str1 [], char str2[]);

/*
 * Menggabungkan dua string C (path) dengan pemisah '/'
 * (Asumsi 'dest' punya cukup memori)
 */
void conCatPath(char* dest, const char* path1, char* path2);

/*
 * Mengubah string str menjadi int
 * (Asumsi str hanya terdiri oleh bilangan)
 */
int strToInt(char* str);

/*
 * Mengubah suatu nilai integer num dengan digit banyak bilangan menjadi sebuah string
 */
void intToStr(int num, int digit, char* dest);

/*
 * Mengembalikan panjang sebuah string
 */
int strLen(char* str);

/* Mengambil angka dari ID string, mengabaikan prefix huruf */
int extractIDNumber(char* id);

/* Membuat string diisi angka 0 */
void emptyStr(char* str, int size);

/* Mengubah string ke waktu */
time_t strToTime(char* str);

/*
 * Menerima input hingga ada titik koma(;) dan menyalinnya ke dest (mengabaikan /n dan spasi)
 */
void readLineWords(char* dest);

/*
 * Menerima input hingga ada titik koma(;) dan menyalinnya ke dest (mengabaikan /n )
 */
void readLineString(char *dest, int maxLen);


#endif