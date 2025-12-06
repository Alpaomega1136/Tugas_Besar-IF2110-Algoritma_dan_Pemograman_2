#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../adt/data/trie.h"

int main()
{
    printf("=== Pengujian Lengkap ADT Trie & Advanced Search ===\n");

    printf("\n[TEST 1] Pengujian trieInit & trieCreateNode:\n");
    TrieNode *userTrie = NULL;
    trieInit(&userTrie);
    if (userTrie != NULL)
    {
        printf("✓ Test PASSED: Trie berhasil diinisialisasi.\n");
    }
    else
    {
        printf("✗ Test FAILED: Trie gagal diinisialisasi.\n");
    }

    printf("\n[TEST 2] Pengujian trieInsert (Single Word):\n");
    trieInsert(&userTrie, "Alice", "USER001");
    trieInsert(&userTrie, "Bob", "USER002");
    trieInsert(&userTrie, "Charlie", "USER003");
    trieInsert(&userTrie, "Alicia", "USER004");
    printf("4 User dimasukkan ke Trie.\n");

    printf("\n[TEST 3] Pengujian trieSearchPrefix (Prefix 'Al'):\n");
    TrieData results[20];
    int count = trieSearchPrefix(userTrie, "Al", results, 20);
    printf("Hasil pencarian prefix 'Al': %d hasil ditemukan.\n", count);
    if (count == 2)
    {
        printf("✓ Test PASSED: Ditemukan 2 hasil (Alice, Alicia).\n");
    }
    else
    {
        printf("✗ Test FAILED: Diharapkan 2 hasil, ditemukan %d.\n", count);
    }
    for (int i = 0; i < count; i++)
    {
        printf("   %d. %s (ID: %s)\n", i + 1, results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n[TEST 4] Pengujian Case Insensitive Search:\n");
    count = trieSearchPrefix(userTrie, "al", results, 20);
    printf("Hasil pencarian prefix 'al' (lowercase): %d hasil ditemukan.\n", count);
    if (count == 2)
    {
        printf("✓ Test PASSED: Case insensitive working.\n");
    }
    else
    {
        printf("✗ Test FAILED: Case insensitive tidak berfungsi.\n");
    }
    for (int i = 0; i < count; i++)
    {
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n[TEST 5] Pengujian Search dengan Prefix Tidak Ada:\n");
    count = trieSearchPrefix(userTrie, "Xyz", results, 20);
    printf("Hasil pencarian prefix 'Xyz': %d hasil ditemukan.\n", count);
    if (count == 0)
    {
        printf("✓ Test PASSED: Tidak ada hasil untuk prefix yang tidak ada.\n");
    }
    else
    {
        printf("✗ Test FAILED: Seharusnya tidak ada hasil.\n");
    }

    printf("\n[TEST 6] Pengujian trieRemove:\n");
    boolean removed = trieRemove(&userTrie, "Bob", "USER002");
    if (removed)
    {
        printf("✓ Bob berhasil dihapus dari Trie.\n");
    }
    else
    {
        printf("✗ Gagal menghapus Bob.\n");
    }

    count = trieSearchPrefix(userTrie, "Bob", results, 20);
    printf("Pencarian 'Bob' setelah remove: %d hasil ditemukan.\n", count);
    if (count == 0)
    {
        printf("✓ Test PASSED: Bob tidak lagi ditemukan setelah remove.\n");
    }
    else
    {
        printf("✗ Test FAILED: Bob masih ditemukan setelah remove.\n");
    }
    for (int i = 0; i < count; i++)
    {
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n[TEST 7] Pengujian Multiple Insert (Same Key, Different ID):\n");
    trieInsert(&userTrie, "Dave", "USER005");
    trieInsert(&userTrie, "Dave", "USER006");
    count = trieSearchPrefix(userTrie, "Dave", results, 20);
    printf("Hasil pencarian 'Dave': %d hasil ditemukan.\n", count);
    if (count == 2)
    {
        printf("✓ Test PASSED: Dapat menyimpan multiple entries dengan key sama.\n");
    }
    else
    {
        printf("✗ Test FAILED: Multiple entries tidak tersimpan.\n");
    }
    for (int i = 0; i < count; i++)
    {
        printf("   %d. %s (ID: %s)\n", i + 1, results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n[TEST 8] Pengujian Post dengan Multi-Word Title:\n");
    TrieNode *postTrie = NULL;
    trieInit(&postTrie);

    trieInsert(&postTrie, "Introduction to BFS", "POST001");
    trieInsert(&postTrie, "Advanced DFS Algorithm", "POST002");
    trieInsert(&postTrie, "BFS Applications", "POST003");
    printf("3 Post dimasukkan ke Trie.\n");

    printf("\n   a) Search 'Introduction':\n");
    count = trieSearchPrefix(postTrie, "Introduction", results, 20);
    printf("   Hasil: %d\n", count);
    for (int i = 0; i < count; i++)
    {
        printf("      - %s (ID: %s)\n", results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n   b) Search 'BFS':\n");
    count = trieSearchPrefix(postTrie, "BFS", results, 20);
    printf("   Hasil: %d\n", count);
    for (int i = 0; i < count; i++)
    {
        printf("      - %s (ID: %s)\n", results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n[TEST 9] Pengujian Subgroddit Search:\n");
    TrieNode *subgrodditTrie = NULL;
    trieInit(&subgrodditTrie);

    trieInsert(&subgrodditTrie, "r/programming", "SUB001");
    trieInsert(&subgrodditTrie, "r/technology", "SUB002");
    trieInsert(&subgrodditTrie, "r/progress", "SUB003");
    trieInsert(&subgrodditTrie, "r/Indonesia", "SUB004");
    printf("4 Subgroddits dimasukkan ke Trie.\n");

    printf("\n   a) Search 'r/pro':\n");
    count = trieSearchPrefix(subgrodditTrie, "r/pro", results, 20);
    printf("   Hasil: %d (Seharusnya 2: r/programming & r/progress)\n", count);
    if (count == 2)
    {
        printf("   ✓ Test PASSED\n");
    }
    else
    {
        printf("   ✗ Test FAILED\n");
    }
    for (int i = 0; i < count; i++)
    {
        printf("      - %s (ID: %s)\n", results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n   b) Search 'r/i' (case insensitive):\n");
    count = trieSearchPrefix(subgrodditTrie, "r/i", results, 20);
    printf("   Hasil: %d (Seharusnya 1: r/Indonesia)\n", count);
    for (int i = 0; i < count; i++)
    {
        printf("      - %s (ID: %s)\n", results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n[TEST 10] Pengujian Edge Cases:\n");

    printf("\n   a) Insert NULL string:\n");
    trieInsert(&userTrie, NULL, "USER007");
    printf("   ✓ Tidak crash saat insert NULL.\n");

    printf("\n   b) Insert empty string:\n");
    trieInsert(&userTrie, "", "USER008");
    printf("   ✓ Tidak crash saat insert empty string.\n");

    printf("\n   c) Search dengan empty string:\n");
    count = trieSearchPrefix(userTrie, "", results, 20);
    printf("   Hasil: %d\n", count);
    for (int i = 0; i < count; i++)
    {
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n   d) Remove string yang tidak ada:\n");
    removed = trieRemove(&userTrie, "NotExists", "USER999");
    if (!removed)
    {
        printf("   ✓ Test PASSED: Remove gagal untuk string yang tidak ada.\n");
    }
    else
    {
        printf("   ✗ Test FAILED: Remove harusnya gagal.\n");
    }

    printf("\n[TEST 11] Pengujian MaxResults Limit:\n");
    count = trieSearchPrefix(userTrie, "A", results, 2); // Limit 2
    printf("Hasil dengan limit 2: %d hasil ditemukan.\n", count);
    if (count <= 2)
    {
        printf("✓ Test PASSED: MaxResults limit bekerja.\n");
    }
    else
    {
        printf("✗ Test FAILED: MaxResults limit tidak bekerja.\n");
    }
    for (int i = 0; i < count; i++)
    {
        printf("   %d. %s (ID: %s)\n", i + 1, results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n[TEST 12] Pengujian Special Characters:\n");
    trieInsert(&userTrie, "User@123", "USER009");
    trieInsert(&userTrie, "User#456", "USER010");
    count = trieSearchPrefix(userTrie, "User", results, 20);
    printf("Hasil pencarian 'User': %d hasil ditemukan.\n", count);
    for (int i = 0; i < count; i++)
    {
        printf("   %d. %s (ID: %s)\n", i + 1, results[i].originalString, results[i].id);
        free(results[i].originalString);
        free(results[i].id);
    }

    printf("\n[TEST 13] Pengujian trieFree (Memory Cleanup):\n");
    trieFree(userTrie);
    trieFree(postTrie);
    trieFree(subgrodditTrie);
    printf("✓ Semua Trie dibersihkan tanpa error.\n");

    printf("\n=== Semua Pengujian Selesai ===\n");
    printf("Total Test: 13 kategori\n");
    printf("Fitur yang diuji:\n");
    printf("  - trieInit\n");
    printf("  - trieCreateNode\n");
    printf("  - trieInsert (single & multiple)\n");
    printf("  - trieSearchPrefix (exact, partial, case-insensitive)\n");
    printf("  - trieRemove\n");
    printf("  - trieFree\n");
    printf("  - Edge cases (NULL, empty, special chars)\n");
    printf("  - MaxResults limit\n");

    return 0;
}