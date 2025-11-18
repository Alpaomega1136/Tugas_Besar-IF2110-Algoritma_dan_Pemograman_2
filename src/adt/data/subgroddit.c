#include "subgroddit.h"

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
    while (NEXT(p) != NIL) {
        p = NEXT(p);
    }
    NEXT(p) = newSubgrodditNode(newSub);
}

Subgroddit* FindSubgrodditByID(ListSubgroddit* list, char* id) {
    if ((*list) == NIL) {
        return NIL;
    }
    else if (strCompare(id, INFO(*list).subgroddit_id)) {
        return &INFO(*list);
    }
    else {
        return FindSubgrodditByID(NEXT(*list), id);
    }
}