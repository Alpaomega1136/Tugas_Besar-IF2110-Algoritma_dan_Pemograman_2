#include <stdio.h>
#include <stdlib.h>
#include "content-mod.h"
#include "adt/mesin/mesinfile.h"

char blacklistWords[MAX_BLACKLIST][MAX_WORD];
int blacklistCount = 0;

void saveBlacklist(char* folderPath) {
    char filePath[300];
    FILE* file;
    conCatPath(filePath, folderPath, "blacklist.csv");

    file = fopen(filePath, "w");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal menyimpan blacklist.csv.\n" COLOR_RESET);
        return;
    }

    for (int i = 0; i < blacklistCount; i++) {
        fprintf(file, "%s\n", blacklistWords[i]);
    }
    
    fclose(file);
}

void loadBlacklist(char* folderPath){
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "blacklist.csv");

    file = fopen(filePath, "r");
    if(file == NULL){
        printf(COLOR_RED "Error: blacklist.csv tidak ditemukan di %s.\n" COLOR_RESET, filePath);
        return;
    }

    START_FILE(file);

    blacklistCount = 0;

    while(!EOP_FILE && blacklistCount < MAX_BLACKLIST){
        if (currentWordFile.Length == 0) break;

        wordToCString(currentWordFile, blacklistWords[blacklistCount]);
        blacklistCount++;

        ADVWORD_FILE();
    }
}

boolean isContentSafe(char* text, char* foundWord){
    boolean safe = true;

    // inisiasi foundword kosong
    foundWord[0] ='\0';

    char* lowerText = toLowerStr(text);
    if(lowerText == NULL){
        return true;
    }
    int textLen = strLen(lowerText);
    int foundCount = 0;

    for(int i = 0; i < blacklistCount; i++){
        char* lowerBad = toLowerStr(blacklistWords[i]);
        if(lowerBad == NULL){
            continue;
        }
        
        int badLen = strLen(lowerBad);
        boolean found = false;

        for(int j = 0; j <= textLen - badLen; j++){
            boolean match = true;
            for(int k = 0; k < badLen; k++){
                if(lowerText[j+k] != lowerBad[k]){
                    match = false;
                    break;
                }
            }

            if(match){
                found = true;
                break;
            }
        }

        if(found){
            if(foundCount > 0){
                int len = strLen(foundWord);
                foundWord[len] = ',';
                foundWord[len+1] = ' ';
                foundWord[len+2] = '\0';
            }

            int len = strLen(foundWord);
            int k = 0;
            while(blacklistWords[i][k] != '\0'){
                foundWord[len+k] = blacklistWords[i][k];
                k++;
            }

            foundWord[len+k] = '\0';

            safe = false;
            foundCount++;
        }

        free(lowerBad);
    }

    free(lowerText);

    return safe;
}