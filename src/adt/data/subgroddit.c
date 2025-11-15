#include "subgroddit.h"

void CreateListSubgroddit(ListSubgroddit* list, int capacity) {
    list->buffer = (Subgroddit*) malloc(capacity * sizeof(Subgroddit));
    list->length = 0;
    list->capacity = capacity;
}

void InsertSubgroddit(ListSubgroddit* list, Subgroddit newSub) {
    if (list->buffer != NULL) {
        list->buffer[list->length] = newSub;
        CreateListPost(&(list->buffer[list->length].posts), 50); // Asumsi kapasitas 50 post
        list->length++;
    }
}

Subgroddit* FindSubgrodditByID(ListSubgroddit* list, char* id) {
    boolean found = false;
    int i = 0;
    while (i < list->length && !found) {
        int j = 0;
        boolean match = true;
        while (list->buffer[i].subgroddit_id[j] != '\0' && id[j] != '\0') {
            if (list->buffer[i].subgroddit_id[j] != id[j]) {
                match = false;
                break;
            }
            j++;
        }
        if (match && list->buffer[i].subgroddit_id[j] == '\0' && id[j] == '\0') {
            found = true;
        } else {
            i++;
        }
    }

    if (found) {
        return &(list->buffer[i]);
        return NULL;
    }
}