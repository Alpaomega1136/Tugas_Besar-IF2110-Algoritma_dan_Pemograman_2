#ifndef __POST_H__
#define __POST_H__

#include "../boolean.h"
#include "commenting.h" 
#include "user/list-user.h" 

#define NIL NULL

/* * Definisi Tipe Data Post
 * Menyimpan informasi satu post, sesuai 'post.csv'
 * Catatan: 'subgroddit_id' tidak perlu disimpan di sini,
 * karena struct Post ini akan berada di dalam 'ListPost'
 * milik struct Subgroddit induknya.
 */
typedef struct {
    char post_id[5];       /* ID unik post (cth: "P001") */
    char subgroddit_id[10]; 
    char author_id[10]; /* ID pembuat post (cth: "USER001") */
    char title[255];
    char content[1000];     /* Asumsi batas karakter */
    char created_at[20];
    int upvotes;
    int downvotes;
    CommentTree comments;   /* Pohon yang menyimpan semua balasan (Tree of Comment) */
} Post;

/* ADT ListPost (List Berkait) tipe ini digunakan untuk menyimpan semua post. */
typedef struct PostNode *PostAddress;
typedef struct PostNode {
    Post info;
    PostAddress next;
} PostNode;

typedef PostAddress ListPost;

/* *** Selektor *** */
#define INFO(p) (p)->info
#define NEXT(p) (p)->next

/* *** Manajemen Memori *** */
/* Mengirimkan address hasil alokasi sebuah elemen */
/* Jika alokasi berhasil, maka address tidak NIL, dan misalnya menghasilkan p,
   maka INFO(p)=x, NEXT(p)=NIL */
/* Jika alokasi gagal, mengirimkan NIL */
PostAddress newPostNode(Post x);

/* I.S. : list sembarang
   F.S. : Terbentuk ListPost list kosong (NIL)
*/
void createListPost(ListPost* list);

/* I.S. : list terdefinisi, mungkin penuh
   F.S. : newPost ditambahkan ke elemen terakhir list. list->length bertambah 1.
          CommentTree di dalam newPost juga diinisialisasi (oleh implementasi .c).
          (Asumsi list tidak penuh)
*/
void insertPost(ListPost* list, Post newPost);

ListPost sortListPostByUpvotes(ListPost *list, boolean asc);

ListPost sortListPostByDate(ListPost *list, boolean asc);

/* I.S. : list terdefinisi, id terdefinisi
   F.S. : Mengembalikan pointer ke Post jika ditemukan,
          mengembalikan NULL jika tidak ditemukan.
          Sangat penting untuk proses LOAD comment.csv.
*/

/* Menampilkan post dengan pengurutan Hot */
void displayPostHeaderHot(Post* p, ListUser* list);

/* Menampilkan post dengan pengurutan New */
void displayPostHeaderNew(Post* p, ListUser* list);

Post *searchPostInList(ListPost list, char *id);

Post *getPostByID(ListPost* list, char* id);

// boolean findPostByID(char* id);

boolean isPostID(char *id);

#endif