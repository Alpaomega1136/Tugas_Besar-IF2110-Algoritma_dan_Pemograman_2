#include "post.h"
#include "subgroddit.h"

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

isPostID(char *id)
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

Post *FindPostGlobal(char *id)
{
    extern ListSubgroddit allSubgroddits;
    for (int i = 0; i < allSubgroddits.length; i++)
    {
        ListPost *currentPostList = &(allSubgroddits.buffer[i].posts);

        Post *foundPost = FindPostByID(currentPostList, id);
        if (foundPost != NULL)
        {
            return foundPost;
        }
    }
    return NULL;
}