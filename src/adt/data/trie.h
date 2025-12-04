#ifndef TRIE_H
#define TRIE_H

#include "adt/boolean.h"
#include <stddef.h>

/* * ADT Trie (Prefix Tree) Revised
 * Mampu menyimpan referensi ID (User ID, Post ID, atau Subgroddit ID)
 */

#define TRIE_CHILDREN 128
#define TRIE_MAX_LEN 256 /* Panjang maksimum string text */
#define TRIE_ID_LEN 20   /* Panjang maksimum ID (e.g., USER001) */

/* Struct untuk menampung hasil pencarian */
typedef struct TrieData
{
    char *originalString; /* Nama asli (Display), e.g., "KebinGanteng" */
    char *id;             /* ID Referensi, e.g., "USER001" */
} TrieData;

typedef struct TrieNode
{
    struct TrieNode *children[TRIE_CHILDREN];
    boolean isEnd;

    /* MENYIMPAN ARRAY OF DATA (Bukan lagi sekadar char**) */
    TrieData *items;
    int itemCount;
    int itemCap;
} TrieNode;

/* Membuat node baru */
TrieNode *trieCreateNode();

/* Inisialisasi root */
void trieInit(TrieNode **rootRef);

/* * Insert data ke Trie.
 * - text: string yang akan dicari (misal: username)
 * - id: id unik entitas tersebut (misal: user_id)
 */
void trieInsert(TrieNode **rootRef, const char *text, const char *id);

/* Remove data berdasarkan text dan ID spesifik */
boolean trieRemove(TrieNode **rootRef, const char *text, const char *id);

/*
 * Search Prefix
 * - results: array of TrieData yang akan diisi oleh fungsi
 * - maxResults: batas maksimal hasil yang diambil
 * - return: jumlah hasil yang ditemukan
 */
int trieSearchPrefix(TrieNode *root, const char *prefix, TrieData *results, int maxResults);

/* Dealokasi seluruh Trie */
void trieFree(TrieNode *root);

#endif /* TRIE_H */