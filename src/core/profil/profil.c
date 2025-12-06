  #include <stdio.h>
#include "profil.h"
#include "core/database.h"

void profile(LoginState *loginState, ListUser *l, GraphSocial *g, ListSubgroddit *s, char* usernameTarget){

    // user belum login
    if(loginState == NULL || !loginState->isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET); 
        return;
    }

    // Mengecek apakah target user terdaftar atau tidak
    int idx = searchUserUsername(*l, usernameTarget);
    if(idx == -1){
        printf(COLOR_RED "Tidak ada pengguna dengan username %s. Harap periksa masukan Anda!\n" COLOR_RESET, usernameTarget); 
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

    if (strCompareSensitive(loginState->currentUsername, usernameTarget)) {
        printf(COLOR_GREEN "\nAnda sedang melihat profil Anda sendiri.\n" COLOR_RESET);
    } else {
        int followerIdx = searchUserUsername(*l, loginState->currentUsername);
        if (followerIdx != -1 && isFollowing(followerIdx, idx)) {
            printf(COLOR_GREEN "\nAnda mengikuti pengguna ini.\n" COLOR_RESET);
        } else {
            printf(COLOR_RED "\nAnda tidak mengikuti pengguna ini.\n" COLOR_RESET);
        }
    }

    Post latest[3];
    int count = 0;
    getThreeLatestPosts(s, USER_ID(&ELMT(*l, idx)), latest, &count);

    if(count == 0){
        if(strCompareSensitive(loginState->currentUsername, usernameTarget)){
            printf(COLOR_RED "\nAnda belum memiliki post\n" COLOR_RESET);
        } else {
            printf(COLOR_RED "\nPengguna ini belum memiliki post\n" COLOR_RESET);
        }
        printf(COLOR_YELLOW "\n---------------------\n" COLOR_RESET);
        return;
    } else {
        printf(COLOR_YELLOW "\nPost Terbaru:\n" COLOR_RESET);
        for(int i = 0; i < count; i++){
            Subgroddit *sub = getSubgrodditByID(s, latest[i].subgroddit_id);
            printf(COLOR_YELLOW "%d. [%s] %s (%d↑) posted: %s\n" COLOR_RESET, i+1, sub->name, latest[i].title, latest[i].upvotes, latest[i].created_at);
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

void getThreeLatestPosts(ListSubgroddit *s, char *userId, Post out[3], int *count){

    ListPost temp;
    createListPost(&temp); // asumsi 1000 max post
    *count = 0;

    SubgrodditAddress sub = *s;
    while(sub != NIL){
        PostAddress cur = INFO(sub).posts;
        while(cur != NIL){
            if(strCompare(INFO(cur).author_id, userId)){
                if(*count < 3){
                    out[*count] = INFO(cur);
                    (*count)++;
                    sortThreeLatest(out, *count);
                } else {
                    if(timeCompare(INFO(cur).created_at, out[2].created_at) == 1){
                        out[2] = INFO(cur);
                        sortThreeLatest(out, *count);
                    }
                }
            }
            cur = NEXT(cur);
        }
        sub = NEXT(sub);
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

    int idx = searchUserId(*l, root->data.author_id);
    if(idx != -1){
        USER_COMMENTCOUNT(&ELMT(*l, idx))++;
    }

    countCommentsInTree(root->firstChild, l);
    countCommentsInTree(root->nextSibling, l);
}

void rebuildPostCount(ListUser *l, ListSubgroddit *s){
    for(int i = 0; i < NEFF(*l); i++){
        USER_POSTCOUNT(&ELMT(*l, i)) = 0;
    }

    SubgrodditAddress sub = *s;
    while(sub != NIL){
        PostAddress p = INFO(sub).posts;
        while(p != NIL){
            char* authorId = INFO(p).author_id;
            int idx = searchUserId(*l, authorId);

            if(idx != -1){
                USER_POSTCOUNT(&ELMT(*l, idx))++;
            }
            p = NEXT(p);
        }
        sub = NEXT(sub);
    }
}

void rebuildCommentCount(ListUser *l, ListSubgroddit *s){
    for(int i = 0; i < NEFF(*l); i++){
        USER_COMMENTCOUNT(&ELMT(*l, i)) = 0;
    }

    SubgrodditAddress sub = *s;
    while(sub != NIL){
        PostAddress p = INFO(sub).posts;
        while(p != NIL){
            countCommentsInTree(INFO(p).comments, l);
            p = NEXT(p);
        }
        sub = NEXT(sub);
    }
}

void rebuildFollowCount(ListUser *l, GraphSocial *g){
     for(int i = 0; i < NEFF(*l); i++){
        USER_FOLLOWINGCOUNT(&ELMT(*l, i)) = 0;
        USER_FOLLOWERSCOUNT(&ELMT(*l, i)) = 0;
    }

    for(int i = 0; i < NEFF(*l); i++){
        for(int j = 0; j < NEFF(*l); j++){
            if(g->matrix[i][j]){
                USER_FOLLOWINGCOUNT(&ELMT(*l, i))++;
                USER_FOLLOWERSCOUNT(&ELMT(*l, j))++;
            }
        }
    }
}

void rebuildUserProfileCount(ListUser *l, ListSubgroddit *s, GraphSocial *g){
    // rebuild post, comment, following, dan followers count 
    rebuildPostCount(l, s);
    rebuildCommentCount(l, s);
    rebuildFollowCount(l, g);
}