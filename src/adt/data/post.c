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

boolean comparePostID(Post p, char* id) {
    for(int i = 0; i < 4; i++) {
        if (p.post_id[i] != id[i])
            return false;
    }
    return true;
}

void createListPost(ListPost* list) {
    (*list) = NIL;
}

void insertPost(ListPost* list, Post newPost) {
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

ListPost copyListPost(ListPost* s) {
    ListPost newS;
    createListPost(&newS);
    PostAddress p = *s;
    while(p != NULL) {
        insertPost(&newS, INFO(p));
        p = NEXT(p);
    }
    return newS;
}

Post* getPostByIdx(ListPost *list, int idx) {
    if (*list == NULL) {
        return NULL;
    }
    else if (idx == 0) {
        return &INFO(*list);
    }
    else {
        return getPostByIdx(&NEXT(*list), idx - 1);
    }
}

void deletePost(ListPost *list, int idx) {
    PostAddress p;
    if (*list != NULL && idx >= 0) {
        deletePost(&NEXT(*list), idx - 1);
        if (idx == 0) {
            p = *list;
            *list = NEXT(*list);
            free(p);
        }
    }
}

ListPost sortListPostByUpvotes(ListPost *list, boolean asc) {
    ListPost unsortedList = copyListPost(list);
    ListPost sortedList;
    createListPost(&sortedList);
    
    while(unsortedList != NULL) {
        PostAddress p = unsortedList;
        int i = 0;
        int extreme = 0;
        int ext_upvote = INFO(p).upvotes;
        while(p != NULL) {
            boolean switchExtreme = ext_upvote > INFO(p).upvotes;
            if (!asc) {
                switchExtreme = ext_upvote < INFO(p).upvotes;
            }
            if (switchExtreme) {
                extreme = i;
            }
            p = NEXT(p);
            i++;
        }
        Post *post = getPostByIdx(&unsortedList, extreme);
        insertPost(&sortedList, *post);
        deletePost(&unsortedList, extreme);
    }
    return sortedList;
}

ListPost sortListPostByDate(ListPost *list, boolean asc) {
    ListPost unsortedList = copyListPost(list);
    ListPost sortedList;
    createListPost(&sortedList);
    
    while(unsortedList != NULL) {
        PostAddress p = unsortedList;
        int i = 0;
        int extreme = 0;
        time_t ext_time = strToTime(INFO(p).created_at);
        
        while(p != NULL) {
            time_t curr_time = strToTime(INFO(p).created_at);
            boolean switchExtreme = difftime(ext_time, curr_time) > 0;
            if (!asc) {
                switchExtreme = difftime(ext_time, curr_time) < 0;
            }
            if (switchExtreme) {
                extreme = i;
            }
            p = NEXT(p);
            i++;
        }
        Post *post = getPostByIdx(&unsortedList, extreme);
        insertPost(&sortedList, *post);
        deletePost(&unsortedList, extreme);
    }
    return sortedList;
}


// Post* getPostByID(ListPost* list, char* id) {
//     if ((*list) == NIL) {
//         return NULL;
//     }
//     else if (comparePostID(INFO(*list), id)) {
//         return &INFO(*list);
//     }
//     else {
//         return getPostByID(&NEXT(*list), id);
//     }
// }

void displayListPostIDs(ListPost* list) {
    PostAddress p = *list;
    while(p != NULL) {
        printf("%s\n", INFO(p).post_id);
        p = NEXT(p);
    }
}

void displayPostHeaderHot(Post* p, ListUser* list) {
    int idx = searchUserId(*list, p->author_id);
    printf("[%s] %s (%d↑ / %d↓) - oleh %s\n", p->post_id, p->title, p->upvotes, -p->downvotes, list->buffer[idx].username);
}

void displayPostHeaderNew(Post* p, ListUser* list) {
    int idx = searchUserId(*list, p->author_id);
    printf("[%s] %s (%s) - oleh %s\n", p->post_id, p->title, p->created_at, list->buffer[idx].username);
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

Post *getPostByID(ListPost* list, char *id)
{
    PostAddress p = *list;
    while (p != NIL) {
        if (strCompare(INFO(p).post_id, id)) {
            return &INFO(p);
        }
        p = NEXT(p);
    }
    return NULL;
}

// boolean findPostByID(char *id){
//     return (getPostByID(id) != NULL);
// }

boolean isPostID(char *id){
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