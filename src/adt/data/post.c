#include "post.h"
#include "utils/string.h"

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

Post* getPostByID(ListPost* list, char* id) {
    if ((*list) == NIL) {
        return NULL;
    }
    else if (strCompare(id, INFO(*list).post_id)) {
        return &INFO(*list);
    }
    else {
        return getPostByID(&NEXT(*list), id);
    }
}