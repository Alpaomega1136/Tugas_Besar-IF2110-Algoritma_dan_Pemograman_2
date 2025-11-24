#include "comment.h"
#include "../database.h"
#include <stdio.h>

int GenerateUniqueCommentID(){
    static int currentMaxID = 0;
    currentMaxID++;
    return currentMaxID;
}

Comment* getCommentByID(int id){
    SubgrodditAddress pSub = globalSubgroddits;

    while (pSub != NIL)
    {
        ListPost pPostList = INFO(pSub).posts;
        PostAddress pPost = pPostList;

        // 2. Iterasi Linked List Post
        while (pPost != NIL)
        {
            Address foundNode = TreeSearchNode(INFO(pPost).comments, id);

            if (foundNode != NULL)
            {
                return &(foundNode->data);
            }
            pPost = NEXT(pPost);
        }
        pSub = NEXT(pSub);
    }
    return NULL;
}

boolean findCommentByID(int id){
    return (getCommentByID(id) != NULL);
}