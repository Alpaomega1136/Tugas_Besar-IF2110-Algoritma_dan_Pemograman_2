#include <stdio.h>
#include <stdlib.h>
#include "string.h"
#include "voting.h"

void CreateListVote(ListVote* lv) {
    lv->first = NULL;
}

Address alokasiVote(Vote v) {
    Address p = (Address)malloc(sizeof(VoteNode));
    if (p != NULL) {
        p->info = v;
        p->next = NULL;
    }
    return p;
}

void dealokasiVote(Address p) {
    free(p);
}

void insertLastVote(ListVote* lv, Vote v){
    Address p = alokasiVote(v);
    if (p == NULL) {
        printf("Alokasi gagal!\n");
        return;
    }
    if (lv->first == NULL) {
        // LIST KOSONG 
        lv->first = p;
        lv->last = p;
    } else {
        // LIST SUDAH BERISI
        lv->last->next = p;
        lv->last = p;
    }
}

Address findVoteNode(ListVote* globalVotes, const char* userID, VoteTargetType targetType, const char* targetID) {
    Address p = globalVotes->first;
    while (p != NULL) {
        Vote* v = &p->info;
        if (v->target_type == targetType && 
            strCompareSensitive(v->user_id, userID) == 0 &&
            strCompareSensitive(v->target_id, targetID) == 0) 
        {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

boolean deleteVote(ListVote* globalVotes, const char* userID, VoteTargetType targetType, const char* targetID, Vote* deletedVote) {
    Address p = globalVotes->first;
    Address prev = NULL;
    
    while (p != NULL) {
        Vote* v = &p->info;
        if (v->target_type == targetType && 
            strCompareSensitive(v->user_id, userID) == 0 &&
            strCompareSensitive(v->target_id, targetID) == 0) 
        {
            *deletedVote = p->info; /* Salin data sebelum dihapus */
            
            if (prev == NULL) {
                globalVotes->first = p->next;
            } else {
                prev->next = p->next;
            }
            dealokasiVote(p);
            return true;
        }
        prev = p;
        p = p->next;
    }
    return false;
}

/* Helper untuk update Karma & Count */
void applyVoteChanges(ListUser* listUser, Post* post, Comment* comment, int karmaChange, int upvoteChange, int downvoteChange) 
{
    User* author = NULL;
    if (post != NULL) {
        author = findUserByID(listUser, post->author_id);
        post->upvotes += upvoteChange;
        post->downvotes += downvoteChange;
    } else if (comment != NULL) {
        author = findUserByID(listUser, comment->author_id);
        comment->upvotes += upvoteChange;
        comment->downvotes += downvoteChange;
    }

    if (author != NULL) {
        author->karma += karmaChange;
    }
}