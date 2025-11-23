#include "subgroddit.h"
#include "utils/string.h"
#include <stdio.h>

SubgrodditAddress newSubgrodditNode(Subgroddit x) {
    SubgrodditAddress p = (SubgrodditAddress)malloc(sizeof(SubgrodditNode));
    if (p != NIL) {
        INFO(p) = x;
        NEXT(p) = NIL;
    }
    return p;
}

boolean compareSubGrodditID(Subgroddit s, char* id) {
    for(int i = 0; i < 4; i++) {
        if (s.subgroddit_id[i] != id[i])
            return false;
    }
    return true;
}



void createListSubgroddit(ListSubgroddit* list) {
    (*list) = NIL;
}

void insertSubgroddit(ListSubgroddit* list, Subgroddit newSub) {
    SubgrodditAddress p = *list;
    if (p == NIL) {
        (*list) = newSubgrodditNode(newSub);
    }
    else {
        while (NEXT(p) != NIL) {
            p = NEXT(p);
        }
        NEXT(p) = newSubgrodditNode(newSub);
    }
}

ListSubgroddit copyListSubgroddit(ListSubgroddit* s) {
    ListSubgroddit* newS;
    createListSubgroddit(newS);
    SubgrodditAddress p = *s;
    while(p != NULL) {
        insertSubgroddit(newS, INFO(p));
    }
    return *newS;
}



Subgroddit* getSubgrodditByID(ListSubgroddit* list, char* id) {
    if ((*list) == NIL) {
        return NULL;
    }
    else if (compareSubGrodditID(INFO(*list), id)) {
        return &INFO(*list);
    }
    else {
        return getSubgrodditByID(&NEXT(*list), id);
    }
}

Subgroddit* getSubgrodditByName(ListSubgroddit* list, char* name) {
    if ((*list) == NIL) {
        return NULL;
    }
    else if (strCompareSensitive(INFO(*list).name, name)) {
        return &INFO(*list);
    }
    else {
        return getSubgrodditByName(&NEXT(*list), name);
    }
}

void createNewSubgrodditID(ListSubgroddit* list, Subgroddit* s) {
    SubgrodditAddress p = (*list);
    if (p == NIL) {
        strCopy(s->subgroddit_id, "S001");
    }
    else {
        while(NEXT(p) != NIL) {
            p = NEXT(p);
        }
        char ID[3];
        for (int i = 0; i < 3; i++) {
            ID[i] = INFO(p).subgroddit_id[i + 1];
        }
        int updatedID = strToInt(ID) + 1;
        emptyStr(s->subgroddit_id, 4);
        intToStr(updatedID, 3, ID);
        s->subgroddit_id[0] = INFO(p).subgroddit_id[0];
        for (int i = 0; i < 3; i++) {
            s->subgroddit_id[i + 1] = ID[i];
        }
    }
}

void addNewSubgroddit(ListSubgroddit* list, char* name) {
    Subgroddit newSub;
    createNewSubgrodditID(list, &newSub);
    strCopy(newSub.name, name);
    createListPost(&(newSub.posts));
    insertSubgroddit(list, newSub);
}

void displaySubgrodditIDs(ListSubgroddit* list) {
    SubgrodditAddress p = (*list);
    while(p != NULL) {
        for (int i = 0; i < 4; i++) {
            printf("%c", INFO(p).subgroddit_id[i]);

        }
        printf("\n");
        p = NEXT(p);

    }
}

void displaySubgrodditNames(ListSubgroddit* list) {
    SubgrodditAddress p = (*list);
    while(p != NULL) {
        printf("[");
        printf("%s", INFO(p).subgroddit_id);
        printf("] %s\n", INFO(p).name);
        p = NEXT(p);
    }
}

void displayPostsInSubgroddit(Subgroddit* s, ListUser* userList, boolean hot, boolean asc) {
    char mode[4];
    if (hot)
        strCopy(mode, "HOT");
    else 
        strCopy(mode, "NEW");
    printf("==================================================\n");
    printf("Subgroddit : %s\n", s->name);
    printf("                                 (Sorted by %s ", mode);
    if (asc)
        printf("↑)\n");
    else
        printf("↓)\n");
    printf("==================================================\n");
    ListPost sorted;
    if (hot) 
        sorted = sortListPostByDate(&(s->posts), asc);
    else
        sorted = sortListPostByUpvotes(&(s->posts), asc);  
    
    ListPost p = sorted;
    while (p != NULL) {
        displayPostHeader(&INFO(p), userList);
        p = NEXT(p);
    }
}