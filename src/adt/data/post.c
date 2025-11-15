#include "post.h"

void CreateListPost(ListPost* list, int capacity) {
    list->buffer = (Post*) malloc(capacity * sizeof(Post));
    list->length = 0;
    list->capacity = capacity;
}

void InsertPost(ListPost* list, Post newPost) {
    if (list->buffer != NULL && list->length < list->capacity) {
        CreateCommentTree(&(newPost.comments));
        list->buffer[list->length] = newPost;
        list->length++;
    }
}

Post* FindPostByID(ListPost* list, char* id) {
    boolean found = false;
    int i = 0;
    while (i < list->length && !found) {
        int j = 0;
        boolean match = true;
        while (list->buffer[i].post_id[j] != '\0' && id[j] != '\0') {
            if (list->buffer[i].post_id[j] != id[j]) {
                match = false;
                break;
            }
            j++;
        }
        
        if (match && list->buffer[i].post_id[j] == '\0' && id[j] == '\0') {
            found = true;
        } else {
            i++;
        }
    }

    if (found) {
        return &(list->buffer[i]); 
    } else {
        return NULL; 
    }
}