#ifndef VOTE_H
#define VOTE_H

#include "../../adt/data/voting.h"

/* Menambah atau mengubah vote (Logic Utama) */
void insertVote(ListVote* globalVotes, ListUser* listUser, ListPost* listPost, CommentTree* listComment, Vote newVote, const char* currentUserID);

/* Membatalkan vote (Logic Utama) */
void undoVote(ListVote* globalVotes, ListUser* listUser, ListPost* listPost, CommentTree* listComment, VoteTargetType targetType, const char* targetID, const char* currentUserID);

#endif