#include "user.h"

void CreateListUser(ListUser* list, int capacity) {
    list->buffer = (User*) malloc(capacity * sizeof(User));
    list->length = 0;
    list->capacity = capacity;
}

void InsertUser(ListUser* list, User newUser) {
    if (list->buffer != NULL) {
        list->buffer[list->length] = newUser;
        list->length++;
    }
}