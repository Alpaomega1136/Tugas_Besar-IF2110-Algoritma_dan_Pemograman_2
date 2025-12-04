#ifndef TRIE_H
#define TRIE_H

#include "adt/boolean.h"
#include <stddef.h>

#define TRIE_CHILDREN 128
#define TRIE_MAX_LEN 256
#define TRIE_ID_LEN 20

typedef struct TrieData
{
    char *originalString;
    char *id;
} TrieData;

typedef struct TrieNode
{
    struct TrieNode *children[TRIE_CHILDREN];
    boolean isEnd;

    TrieData *items;
    int itemCount;
    int itemCap;
} TrieNode;

TrieNode *trieCreateNode();

void trieInit(TrieNode **rootRef);

void trieInsert(TrieNode **rootRef, const char *text, const char *id);

boolean trieRemove(TrieNode **rootRef, const char *text, const char *id);

int trieSearchPrefix(TrieNode *root, const char *prefix, TrieData *results, int maxResults);

void trieFree(TrieNode *root);

#endif