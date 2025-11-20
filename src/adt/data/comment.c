#include "comment.h"

/*
 * Mengalokasikan node baru untuk pohon komentar
 */
CommentAddress AlokasiCommentNode(Comment data) {
    CommentAddress p = (CommentAddress) malloc(sizeof(NodeTree));
    if (p != NULL) {
        p->data = data;
        p->firstChild = NULL;
        p->nextSibling = NULL;
    }
    return p;
}

/*
 * Menginisialisasi pohon komentar (meng-set root jadi NULL)
 */
void CreateCommentTree(CommentTree* root) {
    *root = NULL;
}

/*
 * Mencari node komentar berdasarkan comment_id (Pre-order Traversal)
 */
CommentAddress FindCommentByID(CommentTree root, int id) {
    if (root == NULL) {
        return NULL; // Basis 1: Pohon/sub-pohon kosong
    }
    
    if (root->data.comment_id == id) {
        return root; // Basis 2: Ditemukan di node ini
    }

    // Rekursif: Cari di semua anak (firstChild)
    CommentAddress foundNode = FindCommentByID(root->firstChild, id);
    if (foundNode != NULL) {
        return foundNode;
    }

    // Rekursif: Cari di semua saudara (nextSibling)
    return FindCommentByID(root->nextSibling, id);
}

/*
 * Memasukkan komentar baru ke pohon.
 * Ini adalah fungsi inti untuk LOAD comment.csv
 */
void InsertComment(CommentTree* root, Comment data, int parent_id) {
    CommentAddress newNode = AlokasiCommentNode(data);
    if (newNode == NULL) {
        printf("Error: Alokasi memori gagal untuk komentar baru.\n");
        return;
    }

    if (parent_id == -1) {
        // --- KASUS 1: Ini adalah komentar root-level (balasan ke post) ---
        if (*root == NULL) {
            // Ini adalah komentar pertama di post ini
            *root = newNode;
        } else {
            // Cari saudara terakhir di root level
            CommentAddress temp = *root;
            while (temp->nextSibling != NULL) {
                temp = temp->nextSibling;
            }
            temp->nextSibling = newNode;
        }
    } else {
        // --- KASUS 2: Ini adalah balasan ke komentar lain ---
        // 1. Cari node parent-nya
        CommentAddress parentNode = FindCommentByID(*root, parent_id);
        
        if (parentNode == NULL) {
            // Harusnya tidak terjadi jika .csv urut, tapi ini *safety check*
            printf("Error: Parent comment dengan ID %d tidak ditemukan. Komentar %d tidak bisa ditambahkan.\n", parent_id, data.comment_id);
            free(newNode);
            return;
        }

        // 2. Masukkan sebagai anak dari parentNode
        if (parentNode->firstChild == NULL) {
            // Ini adalah balasan pertama ke komentar parent
            parentNode->firstChild = newNode;
        } else {
            // Cari saudara terakhir di level balasan ini
            CommentAddress temp = parentNode->firstChild;
            while (temp->nextSibling != NULL) {
                temp = temp->nextSibling;
            }
            temp->nextSibling = newNode;
        }
    }
}