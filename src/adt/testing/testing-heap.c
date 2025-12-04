#include <stdio.h>
#include <stdlib.h>
#include "../../utils/string.h"
#include "../../adt/data/heap/heap.h"
#include "../../core/pengguna/pengguna.h"
#include "../../adt/data/graph.h"
#include "../../adt/data/subgroddit.h"

GraphSocial globalSocialGraph;
User* currentUser = NULL;
ListUser globalUsers;
ListSubgroddit globalSubgroddits;

// Helper untuk membuat Post
Post* createDummyPost(char* id, char* title, char* date) {
    Post* p = (Post*) malloc(sizeof(Post));
    if (p == NULL) return NULL;
    
    strCopy(p->post_id, id);
    strCopy(p->title, title);
    strCopy(p->created_at, date);
    
    strCopy(p->author_id, "U000");
    strCopy(p->content, "Dummy Content");
    p->upvotes = 0;
    p->downvotes = 0;
    
    return p;
}

int main() {
    Heap maxH;
    Heap minH;
    
    printf("--- Pengujian ADT Heap ---\n");
    
    Post* p1 = createDummyPost("P001", "Post A (Oldest)", "2025-10-01 10:00:00");
    Post* p2 = createDummyPost("P002", "Post B (Newest)", "2025-12-03 15:00:00");
    Post* p3 = createDummyPost("P003", "Post C (Middle)", "2025-11-15 08:30:00");
    
    // Pengujian createHeap, isEmptyHeap, isFullHeap
    printf("\n1. Pengujian Inisialisasi & Kondisi:\n");
    createHeap(&maxH, true);
    createHeap(&minH, false);
    
    printf("Max Heap dibuat. Size: %d, Empty: %s\n", maxH.size, isEmptyHeap(maxH) ? "True" : "False");
    printf("Min Heap dibuat. Size: %d, Empty: %s\n", minH.size, isEmptyHeap(minH) ? "True" : "False");
    
    if (!isFullHeap(maxH)) {
        printf("Heap belum penuh.\n");
    } else {
        printf("Heap seharusnya belum penuh.\n");
    }

    // Pengujian insertHeap
    printf("\n2. Pengujian insertHeap:\n");
    insertHeap(&maxH, p1);
    insertHeap(&maxH, p2);
    insertHeap(&maxH, p3);

    insertHeap(&minH, p1);
    insertHeap(&minH, p2);
    insertHeap(&minH, p3);

    printf("3 Post dimasukkan ke Max Heap. Size: %d\n", maxH.size);
    printf("3 Post dimasukkan ke Min Heap. Size: %d\n", minH.size);

    // Pengujian extractTop (Max)
    printf("\n3. Pengujian extractTop (Max Heap - Prioritas NEWEST):\n");
    Post* extractedMax = extractTop(&maxH);
    if (extractedMax != NULL && strcmp(extractedMax->post_id, "P002") == 0) {
        printf("Max Heap: Berhasil ekstrak Top Post p2 (Newest). Sisa size: %d\n", maxH.size);
    } else {
        printf("Max Heap: Gagal ekstrak Newest. Ditemukan: %s\n", extractedMax ? extractedMax->post_id : "NULL");
    }

    // Pengujian extractTop (Min)
    printf("\n4. Pengujian extractTop (Min Heap - Prioritas OLDEST):\n");
    Post* extractedMin = extractTop(&minH);
    if (extractedMin != NULL && strcmp(extractedMin->post_id, "P001") == 0) {
        printf("Min Heap: Berhasil ekstrak Top Post p1 (Oldest). Sisa size: %d\n", minH.size);
    } else {
        printf("Min Heap: Gagal ekstrak Oldest. Ditemukan: %s\n", extractedMin ? extractedMin->post_id : "NULL");
    }

    // Pembersihan memori
    printf("\n5. Pembersihan Memori:\n");
    
    free(p1);
    free(p2);
    free(p3);

    printf("Semua alokasi memori Post dibersihkan.\n");
    printf("--- Pengujian Selesai ---\n");
    
    return 0;
}

/* Cara menjalankan : gcc -o test_heap src/adt/testing/testing-heap.c src/adt/data/heap/heap.c src/adt/data/post.c src/adt/data/commenting.c src/adt/data/graph.c src/adt/data/subgroddit.c src/adt/data/user/list-user.c src/adt/data/user/user.c src/utils/string.c src/adt/mesin/mesinkata.cgcc -o test_heap src/adt/testing/testing-heap.c src/adt/data/heap/heap.c src/adt/data/post.c src/adt/data/commenting.c src/adt/data/graph.c src/adt/data/subgroddit.c src/adt/data/user/list-user.c src/adt/data/user/user.c src/utils/string.c src/adt/mesin/mesinkata.c */
// kemudian, jalankan ./test_heap

/* Hasil :
--- Pengujian ADT Heap ---

1. Pengujian Inisialisasi & Kondisi:
Max Heap dibuat. Size: 0, Empty: True
Min Heap dibuat. Size: 0, Empty: True
Heap belum penuh.

2. Pengujian insertHeap:
3 Post dimasukkan ke Max Heap. Size: 3
3 Post dimasukkan ke Min Heap. Size: 3

3. Pengujian extractTop (Max Heap - Prioritas NEWEST):
Max Heap: Berhasil ekstrak Top Post p2 (Newest). Sisa size: 2

4. Pengujian extractTop (Min Heap - Prioritas OLDEST):
Min Heap: Berhasil ekstrak Top Post p1 (Oldest). Sisa size: 2

5. Pembersihan Memori:
Semua alokasi memori Post dibersihkan.
--- Pengujian Selesai ---
*/
