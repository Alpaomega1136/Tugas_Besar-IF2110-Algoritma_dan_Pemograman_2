#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../adt/data/trie.h"

int main()
{
    printf("--- Pengujian Advanced Search (Trie) ---\n");

    TrieNode *userTrie = NULL;
    trieInit(&userTrie);

    printf("\n1. Pengujian trieInsert (Users):\n");
    trieInsert(&userTrie, "Alice", "USER001");
    trieInsert(&userTrie, "Bob", "USER002");
    trieInsert(&userTrie, "Charlie", "USER003");
    trieInsert(&userTrie, "Alicia", "USER004");
    printf("4 User dimasukkan ke Trie.\n");

    printf("\n2. Pengujian trieSearchPrefix (Users dengan prefix 'Al'):\n");
    TrieData results[10];
    int count = trieSearchPrefix(userTrie, "Al", results, 10);
    printf("Hasil pencarian prefix 'Al': %d hasil ditemukan.\n", count);
    if (count == 2 && strcmp(results[0].originalString, "Alice") == 0 && strcmp(results[1].originalString, "Alicia") == 0)
    {
        printf("✓ Test PASSED: Ditemukan Alice dan Alicia.\n");
    }
    else
    {
        printf("✗ Test FAILED: Hasil tidak sesuai harapan.\n");
    }
    for (int i = 0; i < count; i++)
    {
        printf("   %d. %s (ID: %s)\n", i + 1, results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    TrieNode *postTrie = NULL;
    trieInit(&postTrie);

    printf("\n3. Pengujian trieInsert (Posts):\n");
    trieInsert(&postTrie, "Introduction to BFS", "POST001");
    trieInsert(&postTrie, "Advanced DFS", "POST002");
    trieInsert(&postTrie, "BFS Applications", "POST003");
    printf("3 Post dimasukkan ke Trie.\n");

    printf("\n4. Pengujian trieSearchPrefix (Posts dengan prefix 'BFS'):\n");
    count = trieSearchPrefix(postTrie, "BFS", results, 10);
    printf("Hasil pencarian prefix 'BFS': %d hasil ditemukan.\n", count);
    if (count == 1 && strcmp(results[0].originalString, "BFS Applications") == 0)
    {
        printf("✓ Test PASSED: Ditemukan BFS Applications.\n");
    }
    else
    {
        printf("✗ Test FAILED: Hasil tidak sesuai harapan.\n");
    }
    for (int i = 0; i < count; i++)
    {
        printf("   %d. %s (ID: %s)\n", i + 1, results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    TrieNode *subgrodditTrie = NULL;
    trieInit(&subgrodditTrie);

    printf("\n5. Pengujian trieInsert (Subgroddits):\n");
    trieInsert(&subgrodditTrie, "r/programming", "SUB001");
    trieInsert(&subgrodditTrie, "r/technology", "SUB002");
    trieInsert(&subgrodditTrie, "r/progress", "SUB003");
    printf("3 Subgroddits dimasukkan ke Trie.\n");

    printf("\n6. Pengujian trieSearchPrefix (Subgroddits dengan prefix 'r/pro'):\n");
    count = trieSearchPrefix(subgrodditTrie, "r/pro", results, 10);
    printf("Hasil pencarian prefix 'r/pro': %d hasil ditemukan.\n", count);
    if (count == 2)
    {
        printf("✓ Test PASSED: Ditemukan r/programming dan r/progress.\n");
    }
    else
    {
        printf("✗ Test FAILED: Hasil tidak sesuai harapan.\n");
    }
    for (int i = 0; i < count; i++)
    {
        printf("   %d. %s (ID: %s)\n", i + 1, results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n7. Pengujian trieRemove:\n");
    boolean removed = trieRemove(&userTrie, "Bob", "USER002");
    if (removed)
    {
        printf("✓ Bob berhasil dihapus dari Trie.\n");
    }
    else
    {
        printf("✗ Gagal menghapus Bob.\n");
    }

    count = trieSearchPrefix(userTrie, "Bob", results, 10);
    printf("Pencarian 'Bob' setelah remove: %d hasil ditemukan.\n", count);
    if (count == 0)
    {
        printf("✓ Test PASSED: Bob tidak lagi ditemukan.\n");
    }
    else
    {
        printf("✗ Test FAILED: Bob masih ditemukan.\n");
    }
    for (int i = 0; i < count; i++)
    {
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n8. Pembersihan Memori:\n");
    trieFree(userTrie);
    trieFree(postTrie);
    trieFree(subgrodditTrie);
    printf("Semua Trie dibersihkan.\n");

    printf("\n--- Pengujian Selesai ---\n");
    return 0;
}