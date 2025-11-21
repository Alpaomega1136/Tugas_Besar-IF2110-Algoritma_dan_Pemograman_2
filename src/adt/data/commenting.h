#ifndef COMMENTING_H
#define COMMENTING_H

#include "adt/boolean.h"
#include <stdlib.h>

typedef struct
{
   int comment_id;
   char author_id[10];
   char content[280];
   int upvotes;
   int downvotes;
} Comment;

typedef struct NodeTree *Address;
typedef struct NodeTree
{
   Comment data;
   Address firstChild;  // pointer ke anak
   Address nextSibling; // pointer ke saudara
} NodeTree;

typedef Address CommentTree;

void CreateCommentTree(CommentTree *root);

Address AlokasiCommentNode(Comment data);

void DeallocateCommentNode(Address node);

// mencari ID dalam satu pohon
Address TreeSearchNode(CommentTree root, int id);

void TreeInsertComment(CommentTree *root, Comment data, int parent_id);

boolean TreeRemoveComment(CommentTree *root, int delete_id);

#endif
