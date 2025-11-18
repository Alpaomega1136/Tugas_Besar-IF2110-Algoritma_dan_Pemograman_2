#include <stdlib.h>
#include <stdio.h>
#include "string.h"

char toLowerChar(char c){
    if(c >= 'A' && c <= 'Z'){
        return c + ('a' - 'A');
    } else {
        return c;
    }
}

char* toLowerStr(const char* str){
    int len = 0;
    while(str[len] != '\0'){
        len++;
    }

    // Alokasi memori
    char* lowerStr = (char*) malloc((len+1) * sizeof(char));
    if(lowerStr == NULL){
        printf(COLOR_RED "Error: Gagal mengalokasikan memori\n" COLOR_RESET);
        return NULL;
    }

    // Konversi ke huruf kecil
    for(int i = 0; i < len; i++){
        if(str[i] >= 'A' && str[i] <= 'Z'){
            lowerStr[i] = str[i] + ('a' - 'A');
        } else {
            lowerStr[i] = str[i];
        }
    }

    lowerStr[len] = '\0';

    return lowerStr;
}

boolean wordStrCompare(Word str1, char str2[]){
    int i = 0;
    while (i < str1.Length && str2[i] != '\0') {
        if (str1.TabWord[i] != str2[i]) {
            return false;
        }
        i++;
    }
    return (i == str1.Length) && (str2[i] == '\0');
}

void wordToCString(Word w, char* cstring) {
    int i;
    for (i = 0; i < w.Length; i++) {
        cstring[i] = w.TabWord[i];
    }
    cstring[i] = '\0'; 
}

boolean isInteger(Word w){
    int i = 0;
    while(i < w.Length){
        if(i == 0 && w.TabWord[i] == '-'){
            if(w.Length == 1){
                return false;
            }
            i++;
        }
        else if(w.TabWord[i] < '0' || w.TabWord[i] > '9'){
            return false;
        }
        i++;
    }
    return true;
}

int wordToInteger(Word w, int number){
    int i = 0;
    number = 0;
    boolean isNegative = false;
    while(i < w.Length){
        if(i == 0 && w.TabWord[i] == '-'){
            isNegative = true;
            i++;
        }
        else{
        number = number * 10 + (w.TabWord[i] - '0');
        i++;
        }
    }
    if(isNegative){
        number = -number;
    }   
    return number;
}

boolean strCompareSensitive(char str1[], char str2[]){
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0' && str1[i] == str2[i]){
        i++;
    }
    return (str1[i] == '\0') && (str2[i] == '\0');
}

boolean strCompare(char str1[], char str2[]){
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0' && toLowerChar(str1[i]) == toLowerChar(str2[i])){
        i++;
    }
    return (str1[i] == '\0') && (str2[i] == '\0');
}

void strCopy(char* dest, char* src){
    int i = 0;
    while(src[i] != '\0'){
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void strCopyWithLimit(char* dest, char* src, int maxChar){
    int i = 0;
    while(src[i] != '\0' && i < maxChar){
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void conCatPath(char* dest, char* path1, char* path2) {
    int i = 0;
    int j = 0;
    while (path1[i] != '\0') {
        dest[i] = path1[i];
        i++;
    }
    dest[i] = '/';
    i++;
    while (path2[j] != '\0') {
        dest[i] = path2[j];
        i++;
        j++;
    }
    dest[i] = '\0';
}

int length(char* str){
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

int stringToInteger(char* str){
    int i = 0;
    int number = 0;
    int sign = 1;

    // Cek tanda negatif atau positif di awal
    if (str[i] == '-') {
        sign = -1;
        i++;
    } else if (str[i] == '+') {
        i++;
    }

    // Loop konversi char ke int
    while (str[i] != '\0' && str[i] >= '0' && str[i] <= '9') {
        number = number * 10 + (str[i] - '0');
        i++;
    }

    return number * sign;
}

int extractIDNumber(char* id){
    int i = 0;

    while (id[i] != '\0' && (id[i] < '0' || id[i] > '9')) {
        i++;
    }

    if (id[i] == '\0') {
        return -1; 
    }

    return stringToInteger(id + i);
}