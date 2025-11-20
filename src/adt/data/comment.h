#ifndef COMMENT_H
#define COMMENT_H

#include "../boolean.h"
extern ListComment globalComments;

/* === DEFINISI STRUKTUR DATA === */

/* 1. Struct Data Komentar (Sesuai CSV) */
typedef struct {
    int comment_id;         /* ID Unik (Primary Key) */
    char post_id[10];       /* ID Post tempat komentar berada (Foreign Key) */
    char author_id[10];     /* ID Penulis (Foreign Key) */
    int parent_comment_id;  /* ID Komentar Induk (-1 jika Root/Komentar Utama) */
    char content[280];      /* Isi Komentar */
    int upvotes;            /* Jumlah Upvote */
    int downvotes;          /* Jumlah Downvote */
    /* Opsional: Tambahkan Timestamp jika ada di spek lanjut */
} Comment;

/* 2. Node untuk List Global (Linked List) */
typedef struct CommentNode* CommentAddress;
typedef struct CommentNode {
    Comment info;
    CommentAddress next;
} CommentNode;

/* 3. List Global Komentar */
/* Digunakan untuk searching cepat by ID dan menyimpan master data */
typedef struct {
    CommentAddress first;
    CommentAddress last;    /* Disimpan last agar insertLast O(1) */
    int count;              /* Jumlah total komentar */
} ListComment;


/* 4. Node untuk Tree (Representasi Hierarki di dalam Post) */
/* Tetap dipertahankan untuk fitur "Lihat Balasan" */
typedef struct NodeTree* AddressTree;
typedef struct NodeTree {
    Comment data;           /* PERHATIAN: Idealnya ini Pointer, tapi kita pakai Value untuk kemudahan */
    AddressTree firstChild; /* Balasan pertama */
    AddressTree nextSibling;/* Komentar selanjutnya di level sama */
} NodeTree;

typedef AddressTree CommentTree;


/* === SELEKTOR MAKRO (Opsional) === */
#define COMMENT_ID(C)       (C).comment_id
#define COMMENT_POST_ID(C)  (C).post_id
#define COMMENT_AUTHOR(C)   (C).author_id
#define COMMENT_PARENT(C)   (C).parent_comment_id
#define COMMENT_CONTENT(C)  (C).content


/* === FUNGSI MANAJEMEN LIST GLOBAL === */

/* Membuat list komentar kosong */
void CreateListComment(ListComment *L);

/* Menambahkan komentar baru ke akhir list global (dari Load CSV atau Input User) */
void insertLastComment(ListComment *L, Comment C);

/* Mencari Komentar berdasarkan ID di List Global */
/* Mengembalikan POINTER ke data asli di list, agar bisa diedit (vote) langsung */
Comment* getCommentByID(ListComment *L, int commentID);

/* Menghapus komentar dari List Global (Opsional, untuk fitur delete) */
/* Hati-hati: Menghapus di list harus menangani tree juga */
void deleteCommentByID(ListComment *L, int commentID);


/* === FUNGSI MANAJEMEN TREE (HIERARKI) === */

/* Mengalokasikan node tree baru */
AddressTree newTreeNode(Comment C);

/* Membangun pohon komentar untuk satu Post spesifik */
/* Fungsi ini akan memindai ListComment Global, mencari semua komen */
/* yang punya post_id == targetPostID, lalu menyusunnya menjadi Tree */
CommentTree buildCommentTree(ListComment *globalList, char* targetPostID);

/* Mencetak Tree Komentar dengan Indentasi */
void printCommentTree(CommentTree root, int depth, ListComment* globalList);


boolean findCommentByID(int ID);

#endif