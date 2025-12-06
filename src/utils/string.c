#include "string.h"

char toLowerChar(char c){
    if(c >= 'A' && c <= 'Z'){
        return c + ('a' - 'A');
    } else {
        return c;
    }
}

char* toLowerStr(char* str){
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
        number = -1 * number;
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

void conCatPath(char* dest,const char* path1, char* path2) {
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

int strToInt(char* str) {
    int num = 0;
    int i = 0;
    int sign = 1; // Default positif

    // Cek tanda negatif
    if (str[0] == '-') {
        sign = -1;
        i++;
    }

    while (str[i] != '\0') {
        num = num * 10 + (str[i] - '0'); // Menggunakan '0' lebih aman daripada 48
        i++;
    }

    return num * sign;
}

void intToStr(int num, int digit, char* dest) {
    dest[digit] = '\0';
    for (int i = digit - 1; i >= 0; i--) {
        dest[i] = (num % 10) + 48;
        num = (num - (num % 10))/10;
    }
}

int strLen(char* str) {
    int n = 0;
    while(str[n] != '\0') {
        n++;
    }
    
    return n;
}

int extractIDNumber(char* id){
    int i = 0;

    while (id[i] != '\0' && (id[i] < '0' || id[i] > '9')) {
        i++;
    }

    if (id[i] == '\0') {
        return -1; 
    }

    return strToInt(id + i);
}

void emptyStr(char* str, int size) {
    for (int i = 0; i <= size; i++) {
        str[i] = 0;
    }
}

time_t strToTime(char* str) {
    struct tm t = {0};
    char buffer[5];
    int i = 0;
    int k = 0;
    for (int i = 0; i < 4; i++) {
        buffer[i] = str[i];
    }
    buffer[4] = '\0';
    t.tm_year = strToInt(buffer) - 1900;
    for (int i = 0; i < 2; i++) {
        buffer[i] = str[i + 5];
    }
    buffer[2] = '\0';
    t.tm_mon = strToInt(buffer) - 1;
    for (int i = 0; i < 2; i++) {
        buffer[i] = str[i + 8];
    }
    buffer[2] = '\0';
    t.tm_mday = strToInt(buffer);
    for (int i = 0; i < 2; i++) {
        buffer[i] = str[i + 11];
    }
    buffer[2] = '\0';
    t.tm_hour = strToInt(buffer);
    for (int i = 0; i < 2; i++) {
        buffer[i] = str[i + 14];
    }
    buffer[2] = '\0';
    t.tm_min = strToInt(buffer);
    time_t timstamp = mktime(&t);
    return timstamp;
}

void readLineWords(char *dest) {
    // pastikan string awalnya kosong
    dest[0] = '\0';

    STARTWORD();
    if (EndWord) {
        return;
    }

    while (!EndWord) {
        wordToCString(currentWord, dest);
        ADVWORD();
    }
}

void readLineString(char *dest, int maxLen) {
    dest[0] = '\0';

    STARTWORD();
    if (EndWord) {
        return; // user cuma ketik ';'
    }

    int len = 0;
    boolean first = true;

    while (!EndWord) {
        // Tambah spasi antar kata, kecuali kata pertama
        if (!first && len < maxLen - 1) {
            dest[len++] = ' ';
        }
        first = false;

        for (int i = 0; i < currentWord.Length && len < maxLen - 1; i++) {
            dest[len++] = currentWord.TabWord[i];
        }

        ADVWORD(); 
    }

    dest[len] = '\0';
}
