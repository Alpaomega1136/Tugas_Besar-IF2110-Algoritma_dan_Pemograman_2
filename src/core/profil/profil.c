#include <stdio.h>
#include "profil.h"

void profile(LoginState *loginState, ListUser *l, GraphSocial *g, ListPost *p, char* usernameTarget){

    // Mengecek apakah target user terdaftar atau tidak
    int idx = searchUserUsername(*l, usernameTarget);
    if(idx == -1){
        printf(COLOR_RED "Tidak ada pengguna dengan username %s. Harap periksa masukan Anda!" COLOR_RESET, usernameTarget); 
        return;
    }

    printf(COLOR_YELLOW "\nUSER PROFILE : %s\n" COLOR_RESET, usernameTarget);
    printf(COLOR_YELLOW "---------------------\n");
    printf(COLOR_YELLOW "ID: %s\n" COLOR_RESET, USER_ID(&ELMT(*l, idx)));
    printf(COLOR_YELLOW "Karma: %d\n" COLOR_RESET, USER_KARMA(&ELMT(*l, idx)));
    printf(COLOR_YELLOW "Account Created: %s\n" COLOR_RESET, USER_CREATEDAT(&ELMT(*l, idx)));
    printf(COLOR_YELLOW "Posts: %d\n" COLOR_RESET, USER_POSTCOUNT(&ELMT(*l, idx)));
    printf(COLOR_YELLOW "Comments: %d\n" COLOR_RESET, USER_COMMENTCOUNT(&ELMT(*l, idx)));
    printf(COLOR_YELLOW "Followers: %d\n" COLOR_RESET, USER_FOLLOWERSCOUNT(&ELMT(*l, idx)));
    printf(COLOR_YELLOW "Following: %d\n" COLOR_RESET, USER_FOLLOWINGCOUNT(&ELMT(*l, idx)));

    int followerIdx = -1;
    if(loginState != NULL && loginState->isLoggedIn){
        followerIdx = searchUserUsername(*l, loginState->currentUsername);
    }
    int followingIdx = idx;

    if(loginState != NULL && loginState->isLoggedIn && strCompareSensitive(loginState->currentUsername, usernameTarget)){
        printf(COLOR_GREEN "\nAnda sedang melihat profil Anda sendiri.\n" COLOR_RESET);
    } else if(loginState != NULL && loginState->isLoggedIn && IsFollowing(g, followerIdx, followingIdx)){
        printf(COLOR_GREEN "\nAnda mengikuti pengguna ini.\n" COLOR_RESET);
    } else {
        printf(COLOR_RED "\nAnda tidak mengikuti pengguna ini.\n" COLOR_RESET);
    }

    Post latest[3];
    int count = 0;
    getThreeLatestPosts(p, USER_ID(&ELMT(*l, idx)), latest, &count);

    if(count == 0){
        if(strCompareSensitive(loginState->currentUsername, usernameTarget)){
            printf(COLOR_RED "\nAnda belum memiliki post\n" COLOR_RESET);
            printf(COLOR_YELLOW "\n---------------------\n" COLOR_RESET);
            return;
        } else {
            printf(COLOR_RED "\nPengguna ini belum memiliki post\n" COLOR_RESET);
            printf(COLOR_YELLOW "\n---------------------\n" COLOR_RESET);
            return;
        }
    } else {
        printf(COLOR_YELLOW "Post Terbaru:\n" COLOR_RESET);
        for(int i = 0; i < count; i++){
            printf(COLOR_YELLOW "%d. [%s] %s (%d↑) posted: %s" COLOR_RESET, i+1, getSubgrodditByID(&globalSubgroddits, 
                   latest[i].subgroddit_id)->name, latest[i].title, latest[i].upvotes, latest[i].created_at);
        }

        printf(COLOR_YELLOW "\n---------------------\n" COLOR_RESET);
        return;
    }
}

void sortThreeLatest(Post out[3], int count){
    for(int i = 0; i < count - 1; i++){
        for(int j = i + 1; j < count; j++){
            if(timeCompare(out[j].created_at, out[i].created_at) == 1){
                Post temp = out[i];
                out[i] = out[j];
                out[j] = temp;
            }
        }
    }
}

void getThreeLatestPosts(ListPost *p, char *userId, Post out[3], int *count){

    ListPost temp;
    CreateListPost(&temp); // asumsi 1000 max post
    *count = 0;

    PostAddress current = *p;

    while(current != NIL){
        if(strCompare(INFO(current).author_id, userId)){
            if(*count < 3){
                out[*count] = INFO(current);
                (*count)++;
                sortThreeLatest(out, *count);
            } else {
                if(timeCompare(INFO(current).created_at, out[2].created_at) == 1){
                    out[2] = INFO(current);
                    sortThreeLatest(out, *count);
                }
            }
        }
        
        current = NEXT(current);
    }    
}

int timeCompare(char* time1, char* time2){
    int i = 0;

    while(time1[i] != '\0' && time2[i] != '\0'){
        if(time1[i] < time2[i]){
            return -1; // time 1 < time 2
        } 

        if(time1[i] > time2[i]){
            return 1; // time 1 > time 2
        }

        i++;
    }

    return 0; // time 1 = time 2
}

void countCommentsInTree(CommentTree root, ListUser *l){
    if(root == NULL){
        return;
    }

    for(int i = 0; i < NEFF(*l); i++){
        if(strCompare(USER_ID(&ELMT(*l, i)), root->data.author_id)){
            USER_COMMENTCOUNT(&ELMT(*l, i))++;
        }
    }

    countCommentsInTree(root->firstChild, l);
    countCommentsInTree(root->nextSibling, l);
}

void rebuildPostCount(ListUser *l, ListPost p){
    for(int i = 0; i < NEFF(*l); i++){
        USER_POSTCOUNT(&ELMT(*l, i)) = 0;
    }

    PostAddress current = p;
    while(current != NIL){
        char* authorId = INFO(current).author_id;
        int idx = searchUserId(*l, authorId);

        if(idx != -1){
            USER_POSTCOUNT(&ELMT(*l, idx))++;
        } 
        
        current = NEXT(current);
    }
}

void rebuildCommentCount(ListUser *l, ListPost p){
    for(int i = 0; i < NEFF(*l); i++){
        USER_COMMENTCOUNT(&ELMT(*l, i)) = 0;
    }

    PostAddress current = p;
    while(current != NIL){
        countCommentsInTree(INFO(current).comments, l);
        current = NEXT(current);
    }
}

void rebuildFollowCount(ListUser *l, GraphSocial g){
     for(int i = 0; i < NEFF(*l); i++){
        USER_FOLLOWINGCOUNT(&ELMT(*l, i)) = 0;
        USER_FOLLOWERSCOUNT(&ELMT(*l, i)) = 0;
    }

    for(int i = 0; i < g.userCount; i++){
        for(int j = 0; j < g.userCount; j++){
            if(g.matrix[i][j]){
                USER_FOLLOWINGCOUNT(&ELMT(*l, i))++;
                USER_FOLLOWERSCOUNT(&ELMT(*l, j))++;
            }
        }
    }
}

void rebuildUserProfileCount(ListUser *l, ListPost *p, GraphSocial *g){
    // rebuild post, comment, following, dan followers count 
    rebuildPostCount(l, *p);
    rebuildCommentCount(l, *p);
    rebuildFollowCount(l, *g);
}