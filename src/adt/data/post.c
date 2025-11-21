#include "post.h"
#include "subgroddit.h"
#include "utils/string.h"

extern ListSubgroddit globalSubgroddits;

PostAddress newPostNode(Post x) {
    PostAddress p = (PostAddress)malloc(sizeof(PostNode));
    if (p != NIL) {
        INFO(p) = x;
        NEXT(p) = NIL;
    }
    return p;
}

void CreateListPost(ListPost* list) {
    (*list) = NIL;
}

void InsertPost(ListPost* list, Post newPost) {
    PostAddress p = *list;
    if (p == NIL) {
        (*list) = newPostNode(newPost);
    }
    else {
        while (NEXT(p) != NIL) {
            p = NEXT(p);
        }
        NEXT(p) = newPostNode(newPost);
    }
}

// helper untuk getPostByID
Post *searchPostInList(ListPost list, char *id)
{
    if (list == NIL)
    {
        return NULL;
    }
    if (strCompare(id, INFO(list).post_id))
    {
        return &INFO(list);
    }
    return searchPostInList(NEXT(list), id);
}

Post *getPostByID(char *id)
{
    SubgrodditAddress pSub = globalSubgroddits;

    while (pSub != NIL)
    {
        ListPost currentPostList = INFO(pSub).posts;

        Post *foundPost = searchPostInList(currentPostList, id);

        if (foundPost != NULL)
        {
            return foundPost;
        }

        pSub = NEXT(pSub);
    }
    return NULL;
}

boolean findPostByID(char *id)
{
    return (getPostByID(id) != NULL);
}

boolean isPostID(char *id)
{
    if (id[0] != 'P')
    {
        return false;
    }
    int i = 1;
    while (id[i] != '\0')
    {
        if (id[i] < '0' || id[i] > '9')
        {
            return false;
        }
        i++;
    }
    return (i > 1);
}