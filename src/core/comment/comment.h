#ifndef COMMENT_H
#define COMMENT_H

#include "adt/data/commenting.h"
#include "adt/mesin/mesinkata.h"
#include "adt/data/user/list-user.h" // Butuh User
#include "utils/content-mod.h"

/* --- Fungsi Data (Helper) --- */
Comment* getCommentByID(int id);
boolean findCommentByID(int id);
int GenerateUniqueCommentID(); // ID Generator yang lebih aman

/* --- Fungsi Handler (Perintah User) --- */

/* Menangani perintah: COMMENT <POST_ID> <COMMENT_ID> */
void handleComment(Word* buffer, int word_count);

/* Menangani perintah: DELETE_COMMENT <POST_ID> <COMMENT_ID> */
void handleDeleteComment(Word* buffer, int word_count);

/* Helper untuk menampilkan tree komentar (dipakai di VIEW_POST) */
void printCommentTree(CommentTree node, int indent_level, int* counter);

#endif