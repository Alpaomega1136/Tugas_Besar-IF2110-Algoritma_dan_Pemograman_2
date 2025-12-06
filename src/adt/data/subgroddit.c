#include "subgroddit.h"
#include "utils/string.h"
#include "../../core/search/search.h"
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

    insertSubgrodditToTrie(newSub.name, newSub.subgroddit_id);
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
        printf(COLOR_LIGHT_BLUE "[");
        printf("%s", INFO(p).subgroddit_id);
        printf("] %s\n" COLOR_RESET, INFO(p).name);
        p = NEXT(p);
    }
}

void displayPostsInSubgroddit(Subgroddit* s, ListUser* userList, LoginState *loginState, boolean hot, boolean asc) {
    
    if(!loginState->isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if(s->posts == NIL){
        printf(COLOR_YELLOW "Subgroddit %s belum memiliki post.\n" COLOR_RESET, s->name);
        return;
    }
    
    char mode[4];
    if (hot)
        strCopy(mode, "HOT");
    else 
        strCopy(mode, "NEW");

    printf(COLOR_BLUE "\n═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);

    if(hot){
        printf("🔥");
    } else {
        printf("🕓");
    }

    printf(COLOR_LIGHT_BLUE "  Subgroddit: %s (sorted by %s ", s->name, mode);
    if (asc)
        printf("↑)\n" COLOR_RESET);
    else
        printf("↓)\n" COLOR_RESET);

    printf(COLOR_LIGHT_BLUE "═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);

    ListPost sorted;
    if (hot) 
        sorted = sortListPostByDate(&(s->posts), asc);
    else
        sorted = sortListPostByUpvotes(&(s->posts), asc);  
    
    ListPost p = sorted;
    int number = 1; // variabel untuk display nomor (1, 2, 3)
    while (p != NULL) {
        printf(COLOR_LIGHT_BLUE "%d. " COLOR_RESET, number);
        if(hot){
            displayPostHeaderHot(&INFO(p), userList);
        } else {
            displayPostHeaderNew(&INFO(p), userList);
        }
        number++;
        p = NEXT(p);
    }

    printf(COLOR_BLUE "═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);

    printf(COLOR_YELLOW "\nGunakan VIEW_POST <ID> untuk melihat detail postingan.\n" COLOR_RESET);
}