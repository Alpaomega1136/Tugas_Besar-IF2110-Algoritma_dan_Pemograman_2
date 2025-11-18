#ifndef VOTING_H
#define VOTING_H

#include "adt/boolean.h"/* Asumsi: Anda sudah punya user.h dan post.h dari modul lain */
#include "user/list-user.h"     
#include "post.h"
#include "comment.h"

/* === Definisi Tipe Data === */

typedef enum {
    UPVOTE,
    DOWNVOTE
} VoteType;

typedef enum {
    VOTE_POST,
    VOTE_COMMENT
} VoteTargetType;

/* Struktur data Vote */
typedef struct {
    char user_id[10];           /* ID pengguna yang melakukan vote */
    VoteTargetType target_type; /* Tipe target (POST or COMMENT) */
    char target_id[10];         /* ID dari post ("P001") or comment ("3") */
    VoteType vote_type;         /* Jenis vote (UPVOTE or DOWNVOTE) */
} Vote;

/* === Definisi Linked List === */
typedef struct VoteNode* Address;
typedef struct VoteNode {
    Vote info;
    Address next;
} VoteNode;

/* ListVote (Singly Linked List) */
typedef struct {
    Address first;
    Address last;
} ListVote;

/* Membentuk ListVote kosong */
void CreateListVote(ListVote* lv);

/* Menambahkan vote ke akhir list */
void insertLastVote(ListVote* lv, Vote v);

/* Mencari node vote tertentu */
Address findVoteNode(ListVote* globalVotes, const char* userID, VoteTargetType targetType, const char* targetID);

/* Menghapus vote tertentu */
boolean deleteVote(ListVote* globalVotes, const char* userID, VoteTargetType targetType, const char* targetID, Vote* deletedVote);

#endif