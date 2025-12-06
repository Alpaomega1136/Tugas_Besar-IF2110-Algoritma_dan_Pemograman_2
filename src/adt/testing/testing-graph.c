#include <stdio.h>
#include <stdlib.h>
#include "../../utils/string.h"
#include "../../adt/data/graph.h"
#include "../../adt/data/commenting.h"
#include "../../adt/boolean.h"

GraphSocial globalSocialGraph;

int main() {
    int users = 5;
    int followers[MAX_USERS];
    int following[MAX_USERS];
    int count;
    
    printf("--- Pengujian GraphSocial ---\n");

    // createGraph
    createGraph(users);
    printf("Graf dibuat dengan %d user.\n", globalSocialGraph.userCount);

    // addEdge 
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(0, 3);
    // User 4 follow 0, 1
    addEdge(4, 0);
    addEdge(4, 1);
    // User 2 follow 0
    addEdge(2, 0);

    printf("Hubungan dibuat: 0->1, 0->2, 0->3; 4->0, 4->1; 2->0\n");

    // isFollowing
    printf("\n--- Pengujian isFollowing ---\n");
    if (isFollowing(0, 2) == true) {
        printf("User 0 mengikuti User 2.\n");
    } else {
        printf("User 0 seharusnya mengikuti User 2.\n");
    }
    
    if (isFollowing(1, 0) == false) {
        printf("User 1 TIDAK mengikuti User 0.\n");
    } else {
        printf("User 1 seharusnya TIDAK mengikuti User 0.\n");
    }

    // getFollowing 
    printf("\n--- Pengujian getFollowing (User 0) ---\n");
    count = getFollowing(0, following);
    printf("User 0 mengikuti %d orang (Indeks: ", count);
    for (int i = 0; i < count; i++) {
        printf("%d ", following[i]);
    }
    printf("). Seharusnya 3.\n"); 
    
    // getFollowers
    printf("\n--- Pengujian getFollowers (User 0) ---\n");
    count = getFollowers(0, followers);
    printf("User 0 di-follow %d orang (Indeks: ", count);
    for (int i = 0; i < count; i++) {
        printf("%d ", followers[i]);
    }
    printf("). Seharusnya 2 (2, 4).\n");

    // removeEdge
    printf("\n--- Pengujian removeEdge ---\n");
    removeEdge(0, 2); // 0 tidak lagi follow 2

    if (isFollowing(0, 2) == false) {
        printf("Hubungan 0->2 berhasil dihapus.\n");
    } else {
        printf("Hubungan 0->2 GAGAL dihapus.\n");
    }
    
    // Verifikasi getFollowing setelah remove 
    count = getFollowing(0, following);
    printf("User 0 sekarang mengikuti %d orang. Seharusnya 2.\n", count);

    printf("\n--- Pengujian Selesai ---\n");
    return 0;
}

/* Cara menjalankan : gcc -o test_graph \
src/adt/testing/testing-graph.c \
src/adt/data/graph.c \
src/utils/string.c \
src/adt/mesin/mesinkata.c \
src/adt/mesin/mesinkarakter.c \
src/adt/data/commenting.c \
src/adt/data/user/user.c \
src/adt/data/user/list-user.c \
-Isrc, kemudian jalankan ./test_graph */

/* Hasil :
--- Pengujian GraphSocial ---
Graf dibuat dengan 5 user.
Hubungan dibuat: 0->1, 0->2, 0->3; 4->0, 4->1; 2->0

--- Pengujian isFollowing ---
User 0 mengikuti User 2.
User 1 TIDAK mengikuti User 0.

--- Pengujian getFollowing (User 0) ---
User 0 mengikuti 3 orang (Indeks: 1 2 3 ). Seharusnya 3.

--- Pengujian getFollowers (User 0) ---
User 0 di-follow 2 orang (Indeks: 2 4 ). Seharusnya 2 (2, 4).

--- Pengujian removeEdge ---
Hubungan 0->2 berhasil dihapus.
User 0 sekarang mengikuti 2 orang. Seharusnya 2.

--- Pengujian Selesai ---
*/