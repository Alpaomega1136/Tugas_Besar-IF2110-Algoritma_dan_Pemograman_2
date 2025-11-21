#include <stdio.h>
#include <stdlib.h>
#include "string.h"
#include "voting.h"

extern ListUser globalUsers;
extern ListPost globalPost;
extern ListVote globalVotes;
extern User* currentUser;

void CreateListVote(ListVote* lv) {
    globalVotes.first = NULL;
}

VoteAddress alokasiVote(Vote v) {
    VoteAddress p = (VoteAddress)malloc(sizeof(VoteNode));
    if (p != NULL) {
        p->info = v;
        p->next = NULL;
    }
    return p;
}

void dealokasiVote(VoteAddress p) {
    free(p);
}

void insertLastVote(Vote v){
    VoteAddress p = alokasiVote(v);
    if (p == NULL) {
        printf("Alokasi gagal!\n");
        return;
    }
    if (globalVotes.first == NULL) {
        // LIST KOSONG 
        globalVotes.first = p;
        globalVotes.last = p;
    } else {
        // LIST SUDAH BERISI
        globalVotes.last->next = p;
        globalVotes.last = p;
    }
}

VoteAddress getVoteNode(const char* userID, VoteTargetType targetType, const char* targetID) {
    VoteAddress p = globalVotes.first;
    while (p != NULL) {
        Vote* v = &p->info;
        if (v->targetType == targetType && 
            strCompareSensitive(v->userID, userID) == 0 &&
            strCompareSensitive(v->targetID, targetID) == 0) 
        {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

boolean deleteVote(const char* userID, VoteTargetType targetType, const char* targetID, Vote* deletedVote) {
    VoteAddress p = globalVotes.first;
    VoteAddress prev = NULL;
    
    while (p != NULL) {
        Vote* v = &p->info;
        if (v->targetType == targetType && 
            strCompareSensitive(v->userID, userID) == 0 &&
            strCompareSensitive(v->targetID, targetID) == 0) 
        {
            *deletedVote = p->info; /* Salin data sebelum dihapus */
            
            if (prev == NULL) {
                globalVotes.first = p->next;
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

void applyVoteChanges(Post* post, Comment* comment, int karmaChange, int upvoteChange, int downvoteChange) 
{
    User* author = NULL;
    if (post != NULL) {
        author = getUserByID(&globalUsers, post->author_id);
        post->upvotes += upvoteChange;
        post->downvotes += downvoteChange;
    } else if (comment != NULL) {
        author = getUserByID(&globalUsers, comment->author_id);
        comment->upvotes += upvoteChange;
        comment->downvotes += downvoteChange;
    }

    if (author != NULL) {
        author->karma += karmaChange;
    }
}