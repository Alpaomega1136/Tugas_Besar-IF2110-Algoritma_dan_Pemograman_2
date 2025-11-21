#include <stdio.h>
#include <stdlib.h>
#include "list-user.h"
#include "core/database.h"
#include "../../utils/string.h"

void createListUser(ListUser* l){
    NEFF(*l) = 0;
}

boolean isEmptyListUser(ListUser l){
    return (NEFF(l) == 0);
}

boolean isFullListUser(ListUser l){
    return (NEFF(l) == MAX_CAPACITY);
}

void insertLastUser(ListUser* l, User u){
    if(isFullListUser(*l)){
        printf(COLOR_RED "Error: List user sudah penuh\n" COLOR_RESET);
    }
    ELMT(*l, NEFF(*l)) = u;
    NEFF(*l)++;
}

int searchUserUsername(ListUser l, char* username){
    int i = 0;
    boolean found = false;

    while(i < NEFF(l) && !found){
        if(strCompareSensitive(USER_USERNAME(&BUFFER(l)[i]), username)){
            found = true;
        } else {
            i++;
        }
    }
    
    if(found){
        return i;
    } else {
        return -1; // username tidak ditemukan
    }
}

int searchUserId(ListUser l, char* userId){
    int i = 0;
    boolean found = false;

    while(i < NEFF(l) && !found){
        if(strCompareSensitive(USER_ID(&BUFFER(l)[i]), userId)){
            found = true;
        } else {
            i++;
        }
    }
    
    if(found){
        return i;
    } else {
        return -1; // userId tidak ditemukan
    }
}

char* findPasswordByUsername(ListUser l, char* username){
    int index = searchUserUsername(l, username);

    if(index != -1){
        return getUserPassword(&ELMT(l, index));
    } else {
        return NULL; // password tidak ditemukan (karena username tidak ditemukan)
    }
}

User* getUserByID(ListUser* listUser, const char* userID){    
    for (int i = 0; i < listUser->nEff; i++) {
        if (strCompareSensitive(listUser->buffer[i].userId, userID) == 0) {
            return &listUser->buffer[i];
        }
    }
    return NULL;
}

User* getUserByIndeks(ListUser* listUser, int indeks){
    return &listUser->buffer[indeks+1];
}

User* getUserByUsername(ListUser* listUser, char* username){
    for (int i = 0; i < listUser->nEff; i++) {
        if (strCompareSensitive(listUser->buffer[i].userId, username) == 0) {
            return &listUser->buffer[i];
        }
    }
    return NULL;
}
