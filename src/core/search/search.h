#ifndef SEARCH_H
#define SEARCH_H

#include "../../adt/data/trie.h"
#include "../database.h"

/*
 * Modul Search menggunakan tiga Trie terpisah:
 *  - userTrie       : menyimpan username + user_id
 *  - subgrodditTrie : menyimpan nama subgroddit (r/...) + subgroddit_id
 *  - postTrie       : menyimpan judul post + post_id
 * Seluruh path disimpan dalam bentuk lowercase untuk pencarian prefix case-insensitive.
 * Original string dan ID disimpan di node terminal sebagai TrieData.
 */

extern TrieNode *userTrie;
extern TrieNode *subgrodditTrie;
extern TrieNode *postTrie;

/* Inisialisasi awal (membuat root jika belum) */
void initSearchTries();

/* Membangun ulang seluruh Trie dari data global (dipanggil setelah LOAD) */
void rebuildSearchTries();

/* Operasi incremental insert (dipanggil pada event) */
void insertUserToTrie(const char *username, const char *userId);
void insertSubgrodditToTrie(const char *name, const char *subgrodditId);
void insertPostToTrie(const char *title, const char *postId);

/* Operasi remove (dipanggil pada DELETE_POST) */
void removePostFromTrie(const char *title, const char *postId);

/* Fungsi pencarian prefix. Mengisi results dengan TrieData (text + ID) */
int searchUsersByPrefix(const char *prefix, TrieData *results, int maxResults);
int searchSubgrodditsByPrefix(const char *prefix, TrieData *results, int maxResults);
int searchPostsByPrefix(const char *prefix, TrieData *results, int maxResults);

#endif /* SEARCH_H */
