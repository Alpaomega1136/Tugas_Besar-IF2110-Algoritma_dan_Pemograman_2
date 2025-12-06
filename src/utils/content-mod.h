#ifndef CONTENT_MOD_H
#define CONTENT_MOD_H

#include "adt/boolean.h"
#include "utils/string.h"
#include "adt/mesin/mesinkata.h"
#include "utils/TextUserInterface.h"

#define MAX_BLACKLIST 100
#define MAX_WORD 50

extern char blacklistWords[MAX_BLACKLIST][MAX_WORD];
extern int blacklistCount;

/* Menyimpan array blacklistWords ke file blacklist.csv */
void saveBlacklist(char* folderPath);

/* load kata terlarang dari file blacklist.csv */
void loadBlacklist(char* folderPath);

/* Mengecek apakah teks ada dalam blacklist 
   Jika ya, return true & kata yang dilanggar.
   Jika tidak, return false */
boolean isContentSafe(char* text, char* foundWord);

#endif