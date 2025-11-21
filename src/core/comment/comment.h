#ifndef COMMENT_H
#define COMMENT_H

#include "../../adt/data/commenting.h"
#include "../../adt/mesin/mesinfile.h"

Comment *getCommentByID(int id);

boolean findCommentByID(int id);

int GenerateUniqueCommentID();

void handle_comment(Word *buffer, int word_count);

void handle_delete_comment(Word *buffer, int word_count);

#endif