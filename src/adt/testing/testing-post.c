#include <stdio.h>
#include <stdlib.h>
#include "../../utils/string.h"
#include "../../adt/data/commenting.h"
#include "../../adt/data/post.h"

// Print list post
void displayListPost(ListPost list) {
    if (list == NIL) {
        printf("   (List kosong)\n");
        return;
    }
    PostAddress p = list;
    int count = 1;
    while (p != NIL) {
        printf("   %d. [%s] Judul: \"%s\" | Votes: %d - %d | Date: %s\n", 
               count++, 
               p->info.post_id, 
               p->info.title, 
               p->info.upvotes, 
               p->info.downvotes, 
               p->info.created_at);
        p = NEXT(p);
    }
}

int main() {
    ListPost myPosts;
    createListPost(&myPosts);
    
    printf("--- Pengujian ADT ListPost ---\n");
    
    // Data Post
    Post p1 = {"P001", "S001", "U001", "Judul A (Newest, Medium Votes)", "Test content 1", 
        "2025-12-03 10:00:00", 15, 2, NULL
    };
    Post p2 = {"P002", "S001", "U002", "Judul B (Oldest, Highest Votes)", "Test content 2", 
        "2025-12-01 15:30:00", 50, 5, NULL
    };
    Post p3 = {"P003", "S001", "U003", "Judul C (Medium Date, Lowest Votes)", "Test content 3", 
        "2025-12-02 20:00:00", 8, 1, NULL
    };
    Post p4 = {"P004", "S001", "U004", "Judul D (New, Low Votes)", "Test content 4", 
        "2025-12-03 15:00:00", 12, 0, NULL
    };

    // Insert Post
    printf("\n1. Pengujian insertPost:\n");
    insertPost(&myPosts, p2); // 50 votes, 2025-12-01
    insertPost(&myPosts, p1); // 15 votes, 2025-12-03 (10:00)
    insertPost(&myPosts, p4); // 12 votes, 2025-12-03 (15:00)
    insertPost(&myPosts, p3); // 8 votes, 2025-12-02
    printf("   List setelah insert (urutan P2, P1, P4, P3):\n");
    displayListPost(myPosts);

    // Pencarian (searchPostInList)
    printf("\n2. Pengujian searchPostInList:\n");
    Post *found_post = searchPostInList(myPosts, "P003");
    if (found_post != NULL && strcmp(found_post->title, "Judul C (Medium Date, Lowest Votes)") == 0) {
        printf("Post P003 ditemukan. Judul: %s\n", found_post->title);
    } else {
        printf("Post P003 gagal ditemukan.\n");
    }

    found_post = searchPostInList(myPosts, "P999");
    if (found_post == NULL) {
        printf("Post P999 (tidak ada) tidak ditemukan.\n");
    } else {
        printf("Post P999 ditemukan, seharusnya NULL.\n");
    }

    // Pengurutan Berdasarkan Upvotes (Hot) - Descending
    printf("\n3. Pengujian sortListPostByUpvotes (Descending / Hot):\n");
    sortListPostByUpvotes(&myPosts, false);

    printf("   List setelah diurutkan Votes DESC (P2 -> P1 -> P4 -> P3):\n");
    displayListPost(myPosts);

    // Pengurutan Berdasarkan Tanggal (New) - Descending (Terbaru dulu)
    printf("\n4. Pengujian sortListPostByDate (Descending / New):\n");
    sortListPostByDate(&myPosts, false); 
    
    printf("   List setelah diurutkan Date DESC (P4 -> P1 -> P3 -> P2):\n");
    displayListPost(myPosts);
    
    // Pengujian isPostID
    printf("\n5. Pengujian isPostID:\n");
    printf("   P001: %s\n", isPostID("P001") ? "True" : "False");
    printf("   P1234: %s\n", isPostID("P1234") ? "True" : "False");
    printf("   P0A1: %s\n", isPostID("P0A1") ? "True" : "False");
    printf("   0001: %s\n", isPostID("0001") ? "True" : "False");

    // Pembersihan Memori
    printf("\n6. Pembersihan ListPost:\n");
    PostAddress current = myPosts;
    while (current != NIL) {
        PostAddress next = NEXT(current);
        free(current);
        current = next;
    }
    myPosts = NIL;
    printf("   Memori dibersihkan. List: ");
    displayListPost(myPosts);

    printf("\n--- Pengujian Selesai ---\n");
    return 0;
}

/* Cara menjalankan : gcc -o test_post \
src/adt/testing/testing-post.c \
src/adt/data/post.c \
src/adt/data/commenting.c \
src/utils/string.c \
src/adt/mesin/mesinkata.c \
src/adt/mesin/mesinkarakter.c \
src/adt/data/user/list-user.c \
src/adt/data/user/user.c \
-Isrc, kemudian jalankan ./test_post */

/* Hasil : 
--- Pengujian ADT ListPost ---

1. Pengujian insertPost:
   List setelah insert (urutan P2, P1, P4, P3):
   1. [P002] Judul: "Judul B (Oldest, Highest Votes)" | Votes: 50 - 5 | Date: 2025-12-01 15:30:00
   2. [P001] Judul: "Judul A (Newest, Medium Votes)" | Votes: 15 - 2 | Date: 2025-12-03 10:00:00
   3. [P004] Judul: "Judul D (New, Low Votes)" | Votes: 12 - 0 | Date: 2025-12-03 15:00:00
   4. [P003] Judul: "Judul C (Medium Date, Lowest Votes)" | Votes: 8 - 1 | Date: 2025-12-02 20:00:00

2. Pengujian searchPostInList:
Post P003 ditemukan. Judul: Judul C (Medium Date, Lowest Votes)
Post P999 (tidak ada) tidak ditemukan.

3. Pengujian sortListPostByUpvotes (Descending / Hot):
   List setelah diurutkan Votes DESC (P2 -> P1 -> P4 -> P3):
   1. [P002] Judul: "Judul B (Oldest, Highest Votes)" | Votes: 50 - 5 | Date: 2025-12-01 15:30:00
   2. [P001] Judul: "Judul A (Newest, Medium Votes)" | Votes: 15 - 2 | Date: 2025-12-03 10:00:00
   3. [P004] Judul: "Judul D (New, Low Votes)" | Votes: 12 - 0 | Date: 2025-12-03 15:00:00
   4. [P003] Judul: "Judul C (Medium Date, Lowest Votes)" | Votes: 8 - 1 | Date: 2025-12-02 20:00:00

4. Pengujian sortListPostByDate (Descending / New):
   List setelah diurutkan Date DESC (P4 -> P1 -> P3 -> P2):
   1. [P002] Judul: "Judul B (Oldest, Highest Votes)" | Votes: 50 - 5 | Date: 2025-12-01 15:30:00
   2. [P001] Judul: "Judul A (Newest, Medium Votes)" | Votes: 15 - 2 | Date: 2025-12-03 10:00:00
   3. [P004] Judul: "Judul D (New, Low Votes)" | Votes: 12 - 0 | Date: 2025-12-03 15:00:00
   4. [P003] Judul: "Judul C (Medium Date, Lowest Votes)" | Votes: 8 - 1 | Date: 2025-12-02 20:00:00

5. Pengujian isPostID:
   P001: True
   P1234: True
   P0A1: False
   0001: False

6. Pembersihan ListPost:
   Memori dibersihkan. List:    (List kosong)

--- Pengujian Selesai ---
*/