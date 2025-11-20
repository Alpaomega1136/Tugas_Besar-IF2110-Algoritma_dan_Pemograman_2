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
typedef struct NodeTree* CommentAddress;
typedef struct NodeTree {
    Comment data;          /* Data komentar di node ini */
    CommentAddress firstChild;    /* Pointer ke BALASAN PERTAMA (anak) */
    CommentAddress nextSibling;   /* Pointer ke KOMENTAR LAIN di level yang sama (saudara) */
} NodeTree;

/*
 * CommentTree adalah CommentAddress (pointer) ke node *root* pertama.
 * Dalam kasus ini, ini adalah pointer ke komentar pertama 
 * (dengan parent_id = -1). Komentar root-level lainnya 
 * akan terhubung melalui 'nextSibling'.
 */
typedef CommentAddress CommentTree;

CommentAddress AlokasiCommentNode(Comment data);
/* Mengirimkan CommentAddress hasil alokasi sebuah node
   Jika alokasi berhasil, maka CommentAddress tidak NULL, dan berisi 'data',
   'firstChild' dan 'nextSibling' di-set ke NULL.
   Jika alokasi gagal, mengembalikan NULL.
*/

void CreateCommentTree(CommentTree* root);
/* I.S. : root sembarang
   F.S. : root adalah pohon kosong (root = NULL)
*/

CommentAddress FindCommentByID(CommentTree root, int id);
/* I.S. : root terdefinisi, id terdefinisi
   F.S. : Mengembalikan CommentAddress node dengan comment_id = id jika ditemukan.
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

#endif