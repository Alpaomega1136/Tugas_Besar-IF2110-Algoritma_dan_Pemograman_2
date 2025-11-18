#ifndef VOTE_H
#define VOTE_H

#include "../adt/data/voting.h"

/* Menambah atau mengubah vote (Logic Utama) */
void insertVote(ListVote* globalVotes, ListUser* listUser, ListPost* listPost, ListUser* listComment, Vote newVote, const char* currentUserID);

/* Membatalkan vote (Logic Utama) */
void undoVote(ListVote* globalVotes, ListUser* listUser, ListPost* listPost, VoteTargetType targetType, const char* targetID, const char* currentUserID);

#endif