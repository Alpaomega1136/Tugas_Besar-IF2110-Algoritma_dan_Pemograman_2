#include "trie.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../../utils/string.h"

static inline int charIndex(char c)
{
    unsigned char uc = (unsigned char)c;
    if (uc < 128)
        return (int)uc;
    return -1;
}

#define myStrDup(src) strdup(src)

TrieNode *trieCreateNode()
{
    TrieNode *node = (TrieNode *)malloc(sizeof(TrieNode));
    if (node == NULL)
        return NULL;

    for (int i = 0; i < TRIE_CHILDREN; i++)
        node->children[i] = NULL;
    node->isEnd = false;
    node->items = NULL;
    node->itemCount = 0;
    node->itemCap = 0;
    return node;
}

void trieInit(TrieNode **rootRef)
{
    if (*rootRef == NULL)
    {
        *rootRef = trieCreateNode();
    }
}

static void ensureItemCapacity(TrieNode *node)
{
    if (node->itemCount >= node->itemCap)
    {
        int newCap = (node->itemCap == 0) ? 2 : node->itemCap * 2;
        TrieData *newArr = (TrieData *)malloc(sizeof(TrieData) * newCap);

        if (newArr == NULL)
            return;

        for (int i = 0; i < node->itemCount; i++)
        {
            newArr[i] = node->items[i];
        }

        free(node->items);
        node->items = newArr;
        node->itemCap = newCap;
    }
}

void trieInsert(TrieNode **rootRef, const char *text, const char *id)
{
    if (text == NULL || id == NULL)
        return;
    trieInit(rootRef);

    TrieNode *curr = *rootRef;
    int i = 0;
    while (text[i] != '\0')
    {
        char c = toLowerChar(text[i]);
        int idx = charIndex(c);

        if (idx >= 0)
        {
            if (curr->children[idx] == NULL)
            {
                curr->children[idx] = trieCreateNode();
                if (curr->children[idx] == NULL)
                    return;
            }
            curr = curr->children[idx];
        }
        i++;
    }

    curr->isEnd = true;
    ensureItemCapacity(curr);

    if (curr->itemCount < curr->itemCap)
    {
        curr->items[curr->itemCount].originalString = myStrDup(text);
        curr->items[curr->itemCount].id = myStrDup(id);
        curr->itemCount++;
    }
}

static void dfsCollect(TrieNode *node, TrieData *results, int maxResults, int *count)
{
    if (node == NULL || *count >= maxResults)
        return;

    if (node->isEnd)
    {
        for (int i = 0; i < node->itemCount && *count < maxResults; i++)
        {
            results[*count].originalString = myStrDup(node->items[i].originalString);
            results[*count].id = myStrDup(node->items[i].id);
            (*count)++;
        }
    }

    for (int c = 0; c < TRIE_CHILDREN && *count < maxResults; c++)
    {
        if (node->children[c] != NULL)
        {
            dfsCollect(node->children[c], results, maxResults, count);
        }
    }
}

int trieSearchPrefix(TrieNode *root, const char *prefix, TrieData *results, int maxResults)
{
    if (root == NULL || prefix == NULL || maxResults <= 0)
        return 0;

    TrieNode *curr = root;
    int i = 0;
    while (prefix[i] != '\0')
    {
        char c = toLowerChar(prefix[i]);
        int idx = charIndex(c);

        if (idx < 0 || curr->children[idx] == NULL)
        {
            return 0;
        }
        curr = curr->children[idx];
        i++;
    }

    int count = 0;
    dfsCollect(curr, results, maxResults, &count);
    return count;
}

static boolean removeItemFromNode(TrieNode *node, const char *text, const char *id)
{
    for (int i = 0; i < node->itemCount; i++)
    {
        /* Gunakan strcmp dari string.h untuk perbandingan string yang lebih rapi */
        boolean sameStr = (strcmp(node->items[i].originalString, text) == 0);
        boolean sameId = (id == NULL) || (strcmp(node->items[i].id, id) == 0);

        if (sameStr && sameId)
        {
            free(node->items[i].originalString);
            free(node->items[i].id);

            for (int k = i + 1; k < node->itemCount; k++)
            {
                node->items[k - 1] = node->items[k];
            }
            node->itemCount--;
            return true;
        }
    }
    return false;
}

static boolean removeRec(TrieNode **nodeRef, const char *text, const char *id, int pos)
{
    TrieNode *node = *nodeRef;
    if (node == NULL)
        return false;

    if (text[pos] == '\0')
    {
        if (!node->isEnd)
            return false;

        boolean removed = removeItemFromNode(node, text, id);
        if (removed && node->itemCount == 0)
        {
            node->isEnd = false;
        }

        return removed;
    }

    char c = toLowerChar(text[pos]);
    int idx = charIndex(c);
    if (idx < 0 || node->children[idx] == NULL)
        return false;

    return removeRec(&node->children[idx], text, id, pos + 1);
}

boolean trieRemove(TrieNode **rootRef, const char *text, const char *id)
{
    if (rootRef == NULL || *rootRef == NULL)
        return false;
    return removeRec(rootRef, text, id, 0);
}

void trieFree(TrieNode *root)
{
    if (root == NULL)
        return;

    for (int i = 0; i < TRIE_CHILDREN; i++)
    {
        trieFree(root->children[i]);
    }

    if (root->items != NULL)
    {
        for (int j = 0; j < root->itemCount; j++)
        {
            free(root->items[j].originalString);
            free(root->items[j].id);
        }
        free(root->items);
    }

    free(root);
}