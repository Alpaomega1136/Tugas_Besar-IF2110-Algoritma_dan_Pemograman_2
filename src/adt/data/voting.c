#include "voting.h"

void CreateListVote(ListVote* list, int capacity) {
    list->buffer = (Vote*) malloc(capacity * sizeof(Vote));
    list->length = 0;
    list->capacity = capacity;
}

void InsertVote(ListVote* list, Vote newVote) {
    if (list->buffer != NULL) {
        list->buffer[list->length] = newVote;
        list->length++;
    }
}