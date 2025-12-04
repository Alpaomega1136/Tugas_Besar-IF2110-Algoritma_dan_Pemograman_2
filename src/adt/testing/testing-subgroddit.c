#include <stdio.h>
#include <stdlib.h>
#include "../../utils/string.h"
#include "../../adt/data/subgroddit.h"

int main() {
    ListSubgroddit mySubs;
    createListSubgroddit(&mySubs);
    
    printf("--- Pengujian ADT ListSubgroddit (Langsung) ---\n");
    
    ListUser mockUsers;
    LoginState mockLogin;
    
    // Pengujian addNewSubgroddit
    printf("\n1. Pengujian addNewSubgroddit:\n");
    addNewSubgroddit(&mySubs, "r/Programming"); // S001
    addNewSubgroddit(&mySubs, "r/Physics");     // S002
    
    // Pengujian Search
    printf("\n2. Pengujian Search dan Modifikasi:\n");
    Subgroddit *s1 = getSubgrodditByID(&mySubs, "S001");
    
    if (s1 != NULL) {
        printf("[OK] Subgroddit S001 ditemukan: %s\n", s1->name);

        printf("   -> Mengisi Post Mock ke S001:\n");
        
        // Post 101
        Post p101 = {"P101", "S001", "U001", "Post Paling Hot", "Konten P101", "2025-01-01 12:23:56", 50, 0, NULL};
        PostAddress n101 = (PostAddress)malloc(sizeof(PostNode));
        n101->info = p101;
        n101->next = NIL;
        
        // Post 102
        Post p102 = {"P102", "S001", "U002", "Post Terbaru", "Konten P102", "2025-12-03 14:00:00", 10, 0, NULL};
        PostAddress n102 = (PostAddress)malloc(sizeof(PostNode));
        n102->info = p102;
        n102->next = NIL;

        // Post 103
        Post p103 = {"P103", "S001", "U003", "Post Lain", "Konten P103", "2025-11-20 13:32:00", 20, 0, NULL};
        PostAddress n103 = (PostAddress)malloc(sizeof(PostNode));
        n103->info = p103;
        n103->next = NIL;

        s1->posts = n101;
        n101->next = n102;
        n102->next = n103;
        
    } else {
        printf("[FAIL] Subgroddit S001 gagal ditemukan.\n");
    }

    // Pengujian displayPostsInSubgroddit
    printf("\n3. Pengujian displayPostsInSubgroddit:\n");
    
    if (s1 != NULL) {
        printf("\n--- Menampilkan Post (HOT) ---\n");
        displayPostsInSubgroddit(s1, &mockUsers, &mockLogin, true, false); 

        printf("\n--- Menampilkan Post (NEW) ---\n");
        displayPostsInSubgroddit(s1, &mockUsers, &mockLogin, false, false); 
    }

    // Pembersihan Memori
    printf("\n4. Pembersihan ListSubgroddit:\n");
    SubgrodditAddress current = mySubs;
    while (current != NULL) {
        SubgrodditAddress next = current->next;
        
        // Hapus ListPost di dalam Subgroddit
        PostAddress post_curr = current->info.posts;
        while (post_curr != NULL) {
            PostAddress post_next = post_curr->next;
            free(post_curr);
            post_curr = post_next;
        }

        printf("   Membersihkan %s...\n", current->info.name);
        free(current);
        current = next;
    }
    mySubs = NULL;
    printf("Memori ListSubgroddit dibersihkan.\n");

    printf("\n--- Pengujian Selesai ---\n");
    return 0;
}

/* Cara menjalankan : gcc -o test_subgroddit \
src/adt/testing/testing-subgroddit.c \
src/adt/data/subgroddit.c \
src/adt/data/post.c \
src/adt/data/commenting.c \
src/adt/data/user/list-user.c \
src/adt/data/user/user.c \
src/utils/string.c \
src/adt/mesin/mesinkata.c \
src/adt/mesin/mesinkarakter.c \
-Isrc, kemudian jalankan ./test_subgroddit */

/* Hasil : 
--- Pengujian ADT ListSubgroddit (Langsung) ---

1. Pengujian addNewSubgroddit:

2. Pengujian Search dan Modifikasi:
[OK] Subgroddit S001 ditemukan: r/Programming
   -> Mengisi Post Mock ke S001:

3. Pengujian displayPostsInSubgroddit:

--- Menampilkan Post (HOT) ---

═══════════════════════════════════════════════════════════════════════
🔥  Subgroddit: r/Programming (sorted by HOT ↓)
═══════════════════════════════════════════════════════════════════════
1. [P103] Post Lain (20↑ / 0↓) - oleh 
2. [P102] Post Terbaru (10↑ / 0↓) - oleh 
3. [P101] Post Paling Hot (50↑ / 0↓) - oleh 1
═══════════════════════════════════════════════════════════════════════

Gunakan VIEW_POST <ID> untuk melihat detail postingan.

--- Menampilkan Post (NEW) ---

═══════════════════════════════════════════════════════════════════════
🕓  Subgroddit: r/Programming (sorted by NEW ↓)
═══════════════════════════════════════════════════════════════════════
1. [P101] Post Paling Hot (2025-01-01 12:23:56) - oleh 1
2. [P103] Post Lain (2025-11-20 13:32:00) - oleh 
3. [P102] Post Terbaru (2025-12-03 14:00:00) - oleh 
═══════════════════════════════════════════════════════════════════════

Gunakan VIEW_POST <ID> untuk melihat detail postingan.

4. Pembersihan ListSubgroddit:
   Membersihkan r/Programming...
   Membersihkan r/Physics...
Memori ListSubgroddit dibersihkan.

--- Pengujian Selesai ---
*/