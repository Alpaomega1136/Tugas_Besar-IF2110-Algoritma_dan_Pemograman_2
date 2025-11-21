#include "string.h"

boolean WordStrCompare(Word str1, char str2[]){
    int i = 0;
    while (i < str1.Length && str2[i] != '\0') {
        if (str1.TabWord[i] != str2[i]) {
            return false;
        }
        i++;
    }
    return (i == str1.Length) && (str2[i] == '\0');
}

void WordToCString(Word w, char* cstring) {
    int i;
    for (i = 0; i < w.Length; i++) {
        cstring[i] = w.TabWord[i];
    }
    cstring[i] = '\0'; 
}

boolean IsInteger(Word w){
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

int WordToInteger(Word w, int number){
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
        number = -1 * number;
    }   
    return number;
}

boolean StrCompare(char str1[], char str2[]) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0' && str1[i] == str2[i]) {
        i++;
    }
    return (str1[i] == '\0') && (str2[i] == '\0');
}

void ConCatPath(char* dest, char* path1, char* path2) {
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