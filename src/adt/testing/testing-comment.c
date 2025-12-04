#include <stdio.h>
#include <stdlib.h>
#include "../../adt/data/commenting.h"
#include "../../utils/string.h"

int main() {
    CommentTree tree;
    CreateCommentTree(&tree);
    
    printf("--- Pengujian Comment Tree ---\n");

    // Data Komentar
    Comment c1 = {1, "UserA", "Root Comment A", -1};
    Comment c2 = {2, "UserB", "Root Comment B", -1};
    Comment c3 = {3, "UserC", "Reply to A", 1};
    Comment c4 = {4, "UserD", "Reply to C", 3};
    Comment c5 = {5, "UserE", "Reply to A (Sibling)", 1};
    
    // insert root
    TreeInsertComment(&tree, c1, -1);
    TreeInsertComment(&tree, c2, -1);
    
    // insert child
    TreeInsertComment(&tree, c3, 1);
    TreeInsertComment(&tree, c5, 1);
    TreeInsertComment(&tree, c4, 3); // C4 -> C3 -> C1
    
    printf("Struktur: C1 -> (C3 -> C4, C5), C2\n");
    
    // TreeSearchNode
    printf("\n--- Pengujian Search ---\n");
    Address found = TreeSearchNode(tree, 4);
    if (found && found->data.comment_id == 4) {
        printf("Search ID 4 ditemukan. Content: %s\n", found->data.content);
    } else {
        printf("Search ID 4 tidak ditemukan.\n");
    }

    found = TreeSearchNode(tree, 99);
    if (found == NULL) {
        printf("Search ID 99 tidak ditemukan.\n");
    } else {
        printf("Search ID 99 ditemukan, seharusnya NULL.\n");
    }
    
    // TreeRemoveComment
    printf("\n--- Pengujian Remove ---\n");
    
    // Hapus node Child yang punya anak (C3)
    if (TreeRemoveComment(&tree, 3)) {
        printf("Hapus ID 3 (dan turunannya 4) berhasil.\n");
    } else {
        printf("Gagal menghapus ID 3.\n");
    }
    
    // cek C4 apakah sudah hilang
    if (TreeSearchNode(tree, 4) == NULL) {
        printf("ID 4 sudah tidak ada (verifikasi penghapusan). \n");
    } else {
        printf("ID 4 masih ada, seharusnya terhapus.\n");
    }

    // Hapus node Root (C2)
    if (TreeRemoveComment(&tree, 2)) {
        printf("Hapus ID 2 (Root) berhasil.\n");
    } else {
        printf("Gagal menghapus ID 2.\n");
    }

    // Hapus node yang tersisa (C1 dan anaknya C5)
    if (TreeRemoveComment(&tree, 1)) {
        printf("Hapus ID 1 (Root sisa) berhasil.\n");
    } else {
        printf("Gagal menghapus ID 1.\n");
    }

    // Verifikasi Pohon Kosong
    if (tree == NULL) {
        printf("\nPohon kosong setelah semua root dihapus.\n");
    } else {
        printf("Pohon masih ada node setelah penghapusan terakhir.\n");
    }

    printf("\n--- Pengujian Selesai ---\n");

    return 0;
}

/* Cara menjalankan : gcc -o test_comment \
src/adt/testing/testing-comment.c \
src/adt/data/commenting.c \
src/utils/string.c \
src/adt/mesin/mesinkata.c \
src/adt/mesin/mesinkarakter.c \
-Isrc, kemudian jalan ./test_comment*/

/* Hasil :
--- Pengujian Comment Tree ---
Struktur: C1 -> (C3 -> C4, C5), C2

--- Pengujian Search ---
Search ID 4 ditemukan. Content: Reply to C
Search ID 99 tidak ditemukan.

--- Pengujian Remove ---
Hapus ID 3 (dan turunannya 4) berhasil.
ID 4 sudah tidak ada (verifikasi penghapusan). 
Hapus ID 2 (Root) berhasil.
Hapus ID 1 (Root sisa) berhasil.

Pohon kosong setelah semua root dihapus.

--- Pengujian Selesai ---
*/