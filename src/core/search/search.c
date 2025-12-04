#include "search.h"
#include "../../utils/string.h"

TrieNode *userTrie = NULL;
TrieNode *subgrodditTrie = NULL;
TrieNode *postTrie = NULL;

#define MAX_SEARCH_RESULTS_DEFAULT 4096

void initSearchTries()
{
    trieInit(&userTrie);
    trieInit(&subgrodditTrie);
    trieInit(&postTrie);
}

/* Rebuild penuh: kosongkan Trie lama lalu isi ulang dari struktur global */
void rebuildSearchTries()
{
    if (userTrie)
        trieFree(userTrie);
    userTrie = NULL;
    if (subgrodditTrie)
        trieFree(subgrodditTrie);
    subgrodditTrie = NULL;
    if (postTrie)
        trieFree(postTrie);
    postTrie = NULL;
    initSearchTries();

    /* Users */
    for (int i = 0; i < NEFF(globalUsers); i++)
    {
        trieInsert(&userTrie, USER_USERNAME(&ELMT(globalUsers, i)), USER_ID(&ELMT(globalUsers, i)));
    }

    /* Subgroddits & Posts */
    SubgrodditAddress s = globalSubgroddits;
    while (s != NIL)
    {
        trieInsert(&subgrodditTrie, INFO(s).name, INFO(s).subgroddit_id);
        PostAddress p = INFO(s).posts;
        while (p != NIL)
        {
            trieInsert(&postTrie, INFO(p).title, INFO(p).post_id);
            p = NEXT(p);
        }
        s = NEXT(s);
    }
}

void insertUserToTrie(const char *username, const char *userId)
{
    if (username && username[0] != '\0' && userId && userId[0] != '\0')
    {
        trieInsert(&userTrie, username, userId);
    }
}

void insertSubgrodditToTrie(const char *name, const char *subgrodditId)
{
    if (name && name[0] != '\0' && subgrodditId && subgrodditId[0] != '\0')
    {
        trieInsert(&subgrodditTrie, name, subgrodditId);
    }
}

void insertPostToTrie(const char *title, const char *postId)
{
    if (title && title[0] != '\0' && postId && postId[0] != '\0')
    {
        trieInsert(&postTrie, title, postId);
    }
}

void removePostFromTrie(const char *title, const char *postId)
{
    if (title && title[0] != '\0' && postId && postId[0] != '\0')
    {
        trieRemove(&postTrie, title, postId);
    }
}

int searchUsersByPrefix(const char *prefix, TrieData *results, int maxResults)
{
    if (maxResults <= 0)
        return 0;
    return trieSearchPrefix(userTrie, prefix, results, maxResults);
}

int searchSubgrodditsByPrefix(const char *prefix, TrieData *results, int maxResults)
{
    if (maxResults <= 0)
        return 0;
    return trieSearchPrefix(subgrodditTrie, prefix, results, maxResults);
}

int searchPostsByPrefix(const char *prefix, TrieData *results, int maxResults)
{
    if (maxResults <= 0)
        return 0;
    return trieSearchPrefix(postTrie, prefix, results, maxResults);
}
