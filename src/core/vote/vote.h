#ifndef VOTE_H
#define VOTE_H

#include "../../adt/data/voting.h"
#include "../../adt/data/commenting.h"
#include "../../adt/data/post.h"
#include "utils/string.h"
#include "core/database.h"
#include "core/comment/comment.h"

/* Menambah atau mengubah vote (Logic Utama) */
void insertVote(Vote newVote, const char* postID);

/* Membatalkan vote (Logic Utama) */
void undoVote(VoteTargetType targetType, const char* targetID, const char* postID);

void handleUpComment(Word* buffer, int wordCount);

void handleDownComment(Word* buffer, int wordCount);

void handleUndoComment(Word* buffer, int wordCount);

void handleUpPost(Word* buffer, int wordCount);

void handleDownPost(Word* buffer, int wordCount);

void handleUndoPost(Word* buffer, int wordCount);

#endif