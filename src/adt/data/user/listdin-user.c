#include <stdio.h>
#include <stdlib.h>
#include "listdin-user.h"

void createListUser(ListUser* l, int capacity){
    BUFFER(*l) = (User *) malloc(capacity * sizeof(User));
    // Mengecek apakah proses malloc berhasil
    if(BUFFER(*l) == NULL){
        printf(COLOR_RED "Error: Gagal mengalokasikan memori\n" COLOR_RESET);
        return;
    }
    NEFF(*l) = 0;
    CAPACITY(*l) = capacity;
}

void dealloctListUser(ListUser* l){
    free(BUFFER(*l));
    NEFF(*l) = 0;
    CAPACITY(*l) = 0;
}

boolean isEmptyListUser(ListUser l){
    return (NEFF(l) == 0);
}

boolean isFullListUser(ListUser l){
    return (NEFF(l) == CAPACITY(l));
}

void insertLastUser(ListUser* l, User u){
    if(isFullListUser(*l)){
        int newCapacity = CAPACITY(*l) + 1;
        User* newBuffer = (User *) realloc(BUFFER(*l), newCapacity * sizeof(User));
        // Mengecek apakah proses realloc berhasil
        if(newBuffer == NULL){
            printf(COLOR_RED "Error: Gagal mengalokasikan memori tambahan\n" COLOR_RESET);
            return;
        }
        BUFFER(*l) = newBuffer;
        CAPACITY(*l) = newCapacity;
    }
    BUFFER(*l)[NEFF(*l)] = u;
    NEFF(*l)++;
}

int searchUserUsername(ListUser l, char* username){
    for(int i = 0; i < NEFF(l); i++){
        if(strCompare(USER_USERNAME(BUFFER(l)[i]), username)){
            return i;
        }
    }

    return -1; // username tidak ditemukan
}

char* findPasswordByUsername(ListUser l, char* username){
    for(int i = 0; i < NEFF(l); i++){
        if(strCompare(USER_USERNAME(BUFFER(l)[i]), username)){
            return USER_PASSWORD(BUFFER(l)[i]);
        }
    }

    return NULL; // password tidak ditemukan (karena username tidak ditemukan)
}
