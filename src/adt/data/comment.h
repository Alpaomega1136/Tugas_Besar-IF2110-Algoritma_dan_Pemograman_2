#ifndef __COMMENT_H__
#define __COMMENT_H__

#include "adt/boolean.h"
#include <stdlib.h> 
#include <stdio.h>  

/* Tipe Data Comment menyimpan informasi satu komentar, sesuai 'comment.csv' */
typedef struct {
    int comment_id;        // ID unik komentar (cth: 1, 2, 3, ...)
    char author_id[10];    // ID pembuat komentar (cth: "USER001")
    char content[280];     /* Isi komentar (Asumsi batas karakter) */
    int upvotes;
    int downvotes;
} Comment;

/* Node Pohon Komentar menggunakan representasi First Child, Next Sibling*/
typedef struct NodeTree* Address;
typedef struct NodeTree {
    Comment data;          /* Data komentar di node ini */
    Address firstChild;    /* Pointer ke BALASAN PERTAMA (anak) */
    Address nextSibling;   /* Pointer ke KOMENTAR LAIN di level yang sama (saudara) */
} NodeTree;

/*
 * CommentTree adalah Address (pointer) ke node *root* pertama.
 * Dalam kasus ini, ini adalah pointer ke komentar pertama 
 * (dengan parent_id = -1). Komentar root-level lainnya 
 * akan terhubung melalui 'nextSibling'.
 */
typedef Address CommentTree;

Address AlokasiCommentNode(Comment data);
/* Mengirimkan Address hasil alokasi sebuah node
   Jika alokasi berhasil, maka Address tidak NULL, dan berisi 'data',
   'firstChild' dan 'nextSibling' di-set ke NULL.
   Jika alokasi gagal, mengembalikan NULL.
*/

void CreateCommentTree(CommentTree* root);
/* I.S. : root sembarang
   F.S. : root adalah pohon kosong (root = NULL)
*/

Address FindCommentByID(CommentTree root, int id);
/* I.S. : root terdefinisi, id terdefinisi
   F.S. : Mengembalikan Address node dengan comment_id = id jika ditemukan.
          Mengembalikan NULL jika tidak ditemukan.
          Pencarian dilakukan secara Pre-Order.
*/


void InsertComment(CommentTree* root, Comment data, int parent_id);
/* I.S. : root terdefinisi (mungkin kosong), data dan parent_id terdefinisi
   F.S. : Node baru dengan 'data' dialokasi dan dimasukkan ke pohon.
          Jika parent_id == -1, node baru ditambahkan sebagai saudara
          dari node root-level terakhir.
          Jika parent_id != -1, node baru ditambahkan sebagai anak (balasan)
          dari node dengan comment_id = parent_id.
*/

Comment *FindCommentGlobal(int id);
/* I.S. : id terdefinisi
   F.S. : Mengembalikan pointer ke Comment jika ditemukan di salah satu Post di semua Subgroddit,
          mengembalikan NULL jika tidak ditemukan.
*/

int GenerateUniqueCommentID();
/* I.S. : -
   F.S. : Mengembalikan ID komentar unik yang belum pernah digunakan sebelumnya.
*/

void DeleteCommentNode(Address node);
/* I.S. : node terdefinisi
   F.S. : Menghapus node komentar beserta semua anak dan saudara di bawahnya.
          Mengembalikan node yang telah dihapus.
*/

void DeallocateComment(Address node);
/* I.S. : node terdefinisi
   F.S. : Membersihkan memori node dan seluruh anaknya.
*/

boolean RemoveComment(CommentTree *root, int id);
/* I.S. : root terdefinisi, id terdefinisi
   F.S. : Menghapus node dengan comment_id = id dari pohon.
          Mengembalikan true jika penghapusan berhasil, false jika id tidak ditemukan.
*/

#endif