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

    u->postCount = 0;
    u->commentCount = 0;
    u->followersCount = 0;
    u->followingCount = 0;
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

void setUserID(User *u, char* newId){
    strCopyWithLimit(USER_ID(*u), newId, 9);
}

void setUserUsername(User *u, char* newUsername){
    strCopyWithLimit(USER_USERNAME(*u), newUsername, 255);
}

void setUserPassword(User *u, char* newPassword){
    strCopyWithLimit(USER_PASSWORD(*u), newPassword, 20);
}

void setUserKarma(User *u, int newKarma){
    USER_KARMA(*u) = newKarma;
}

/* INCREMENT & DECREMENT */

void incrementPostCount(User *u) {
    u->postCount++;
}

void decrementPostCount(User *u) {
    if (u->postCount > 0) {
        u->postCount--;
    }
}

void incrementCommentCount(User *u) {
    u->commentCount++;
}

void decrementCommentCount(User *u) {
    if (u->commentCount > 0) {
        u->commentCount--;
    }
}

void incrementFollowersCount(User *u) {
    u->followersCount++;
}

void decrementFollowersCount(User *u) {
    if (u->followersCount > 0) {
        u->followersCount--;
    }
}

void incrementFollowingCount(User *u) {
    u->followingCount++;
}

void decrementFollowingCount(User *u) {
    if (u->followingCount > 0) {
        u->followingCount--;
    }
}

