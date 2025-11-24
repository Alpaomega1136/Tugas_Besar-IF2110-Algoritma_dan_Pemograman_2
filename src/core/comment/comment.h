#ifndef COMMENT_H
#define COMMENT_H

#include "adt/data/commenting.h"
#include "adt/mesin/mesinkata.h"

Comment* getCommentByID(int id);

boolean findCommentByID(int id);

int GenerateUniqueCommentID();

#endif