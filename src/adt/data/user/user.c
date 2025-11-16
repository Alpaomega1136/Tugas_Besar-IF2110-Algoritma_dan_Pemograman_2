#include <stdlib.h> 
#include <stdio.h>  
#include "user.h"

/* KONSTRUKTOR*/

void createUser(User *u, char* userId, char* username, char* password, int karma, char* createdAt){
    // Menyalin data menggunakan fungsi strCopyWithLimit (copy string dengan memiliki batas max char)
    strCopyWithLimit(USER_ID(*u), userId, 9);
    strCopyWithLimit(USER_USERNAME(*u), username, 255);
    strCopyWithLimit(USER_PASSWORD(*u), password, 20);
    
    USER_KARMA(*u) = karma;
    strCopyWithLimit(USER_CREATEDAT(*u), createdAt, 19);
}

/* SELEKTOR */

char* getUserId(User u){
    return USER_ID(u);
}

char* getUserUsername(User u){
    return USER_USERNAME(u);
}

char* getUserPassword(User u){
    return USER_PASSWORD(u);
}

int getUserKarma(User u){
    return USER_KARMA(u);
}

char* getUserCreatedAt(User u){
    return USER_CREATEDAT(u);
}

/* MUTATOR */

void setUserID(User *u, int newId){
    strCopyWithLimit(USER_ID(*u), newId, 9);
}

void setUserUsername(User *u, char* newUsername){
    strCopyWithLimit(USER_USERNAME(*u), newUsername, 255);
}

void setUserPassword(User *u, char* newPassword){
    strCopyWithLimit(USER_PASSWORD(*u), newPassword, 20);
}

void setUserKarma(User *u, char* newKarma){
    USER_KARMA(*u) = newKarma;
}

