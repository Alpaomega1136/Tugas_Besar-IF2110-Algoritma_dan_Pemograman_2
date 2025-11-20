#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "comment.h"

/* === LIST GLOBAL IMPLEMENTATION === */

void CreateListComment(ListComment *L) {
    L->first = NULL;
    L->last = NULL;
    L->count = 0;
}

void insertLastComment(ListComment *L, Comment C) {
    CommentAddress P = (CommentAddress)malloc(sizeof(CommentNode));
    if (P != NULL) {
        P->info = C;
        P->next = NULL;
        
        if (L->first == NULL) {
            L->first = P;
            L->last = P;
        } else {
            L->last->next = P;
            L->last = P;
        }
        L->count++;
    }
}

/* PENCARIAN O(N) di List Linear - Jauh lebih mudah daripada rekursif Tree */
Comment* getCommentByID(ListComment *L, int commentID) {
    CommentAddress P = L->first;
    while (P != NULL) {
        if (P->info.comment_id == commentID) {
            return &P->info; // Mengembalikan ALAMAT data asli
        }
        P = P->next;
    }
    return NULL;
}

/* === TREE IMPLEMENTATION === */

AddressTree newTreeNode(Comment C) {
    AddressTree P = (AddressTree)malloc(sizeof(NodeTree));
    if (P != NULL) {
        P->data = C;
        P->firstChild = NULL;
        P->nextSibling = NULL;
    }
    return P;
}

/* Helper untuk insert node ke tree (rekursif/iteratif) */
void addChildToTree(CommentTree *root, Comment C) {
    AddressTree newNode = newTreeNode(C);
    if (*root == NULL) {
        *root = newNode;
    } else {
        // Jika sudah ada root, kita perlu logika parent-child
        // Tapi karena kita membangun ulang, logika ini ada di buildCommentTree
        // Fungsi ini hanya helper sederhana jika parentnya sudah ketemu
    }
}

/* * LOGIKA MEMBANGUN TREE DARI LIST GLOBAL 
 * Ini adalah fungsi "Mahal" (Kompleksitas Tinggi), 
 * tapi menjamin Tree sesuai dengan List Global.
 */
CommentTree buildCommentTree(ListComment *globalList, char* targetPostID) {
    // 1. Kumpulkan semua komentar milik Post ini dalam array sementara/list sementara
    //    karena tree butuh parent ada duluan sebelum child.
    //    Asumsi: Di CSV/List, Parent selalu muncul sebelum Child (ID 1 sebelum ID 2).
    
    CommentTree root = NULL;
    // Array of pointer untuk mapping ID ke AddressTree agar pencarian parent O(1)
    // Asumsi ID maksimal 1000. Jika lebih, pakai Hash Map atau Linked List search.
    AddressTree nodeMap[1000]; 
    memset(nodeMap, 0, sizeof(nodeMap)); // Init NULL

    CommentAddress P = globalList->first;
    
    while (P != NULL) {
        // Filter: Hanya ambil komentar untuk Post ini
        if (strcmp(P->info.post_id, targetPostID) == 0) {
            
            // Buat Node Tree baru
            AddressTree newNode = newTreeNode(P->info);
            
            // Simpan di map agar anak-anaknya bisa nemuin bapaknya nanti
            if (P->info.comment_id < 1000) {
                nodeMap[P->info.comment_id] = newNode;
            }

            // Cek Parent
            if (P->info.parent_comment_id == -1) {
                // Ini adalah Root Comment (Komentar Utama)
                // Masukkan ke level teratas (Next Sibling logic)
                if (root == NULL) {
                    root = newNode;
                } else {
                    // Cari sibling terakhir di level root
                    AddressTree temp = root;
                    while (temp->nextSibling != NULL) {
                        temp = temp->nextSibling;
                    }
                    temp->nextSibling = newNode;
                }
            } else {
                // Ini adalah Balasan (Reply)
                // Cari parentnya di map
                int parentID = P->info.parent_comment_id;
                AddressTree parentNode = nodeMap[parentID];
                
                if (parentNode != NULL) {
                    // Masukkan sebagai anak dari parentNode
                    if (parentNode->firstChild == NULL) {
                        parentNode->firstChild = newNode;
                    } else {
                        // Masukkan di akhir sibling list milik firstChild
                        AddressTree temp = parentNode->firstChild;
                        while (temp->nextSibling != NULL) {
                            temp = temp->nextSibling;
                        }
                        temp->nextSibling = newNode;
                    }
                }
            }
        }
        P = P->next;
    }
    
    return root;
}