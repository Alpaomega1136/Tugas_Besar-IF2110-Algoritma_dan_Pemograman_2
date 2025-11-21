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
        return getSubgrodditByName(&NEXT(*list), name);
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
        char ID[3];
        for (int i = 0; i < 3; i++) {
            ID[i] = INFO(p).subgroddit_id[i + 1];
        }
        int updatedID = strToInt(ID) + 1;
        char* newID;
        intToStr(updatedID, 3, ID);
        newID[0] = INFO(p).subgroddit_id[0];
        for (int i = 0; i < 3; i++) {
            newID[i + 1] = ID[i];
        }
        return newID;
    }
}

void addNewSubgroddit(ListSubgroddit* list, char* name) {
    Subgroddit newSub;
    strCopy(newSub.subgroddit_id, createNewSubgrodditID(list));
    //strCopy(newSub.subgroddit_id, "S009");
    strCopy(newSub.name, name);
    
    CreateListPost(&(newSub.posts));
    InsertSubgroddit(list, newSub);
}

void displaySubgrodditIDs(ListSubgroddit* list) {
    SubgrodditAddress p = (*list);
    while(p != NULL) {
        for (int i = 0; i < 4; i++)
            printf("%c", INFO(p).subgroddit_id[i]);
        printf("\n");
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