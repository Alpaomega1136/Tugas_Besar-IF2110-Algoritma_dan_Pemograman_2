#ifndef __STRING_H__
#define __STRING_H__
#include "adt/boolean.h"
#include "adt/mesinkata.h"

boolean StrCompare(Word str1, char str2[]);

void WordToCString(Word w, char* cstring);

boolean IsInteger(Word w);

int WordToInteger(Word w, int number);
#endif