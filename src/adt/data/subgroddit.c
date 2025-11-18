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



void CreateListSubgroddit(ListSubgroddit* list) {
    (*list) = NIL;
}

void InsertSubgroddit(ListSubgroddit* list, Subgroddit newSub) {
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

Subgroddit* getSubgrodditByID(ListSubgroddit* list, char* id) {
    if ((*list) == NIL) {
        return NULL;
    }
    else if (strCompare(id, INFO(*list).subgroddit_id)) {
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
    else if (strCompare(name, INFO(*list).name)) {
        return &INFO(*list);
    }
    else {
        return getSubgrodditByID(&NEXT(*list), name);
    }
}

char* createNewSubgrodditID(ListSubgroddit* list) {
    SubgrodditAddress p = (*list);
    if (p == NIL) {
        return "S001";
    }
    else {
        while(NEXT(p) != NIL) {
            p = NEXT(p);
        }
        char* newID;
        strCopy(newID, INFO(p).subgroddit_id);
        strCopy(newID + 1, intToStr(strToInt(newID + 1) + 1, 3));
        return newID;
    }
}

void addNewSubgroddit(ListSubgroddit* list, char*name) {
    Subgroddit newSub;
    strCopy(newSub.name, name);
    strCopy(newSub.subgroddit_id, createNewSubgrodditID(list));
    CreateListPost(newSub.posts);
    InsertSubgroddit(list, newSub);
}

void displaySubgrodditIDs(ListSubgroddit* list) {
    SubgrodditAddress p = (*list);
    while(p != NULL) {
        printf("%s\n", INFO(p).subgroddit_id);
        p = NEXT(p);
    }
}

void displaySubgrodditNames(ListSubgroddit* list) {
    SubgrodditAddress p = (*list);
    while(p != NULL) {
        printf("%s\n", INFO(p).name);
        p = NEXT(p);
    }
}