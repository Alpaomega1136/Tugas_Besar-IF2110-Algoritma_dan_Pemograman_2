#ifndef VOTING_H
#define VOTING_H

#include "adt/boolean.h"/* Asumsi: Anda sudah punya user.h dan post.h dari modul lain */
#include "user/list-user.h"
#include "graph.h"
#include "subgroddit.h"
#include "post.h"
#include "voting.h"

extern ListUser globalUsers;
extern ListPost globalPost;
extern ListComment globalComments;
extern ListVote globalVotes;
extern User* currentUser;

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
    char userID[10];           /* ID pengguna yang melakukan vote */
    VoteTargetType targetType; /* Tipe target (POST or COMMENT) */
    char targetID[10];         /* ID dari post ("P001") or comment ("3") */
    VoteType voteType;         /* Jenis vote (UPVOTE or DOWNVOTE) */
} Vote;

/* === Definisi Linked List === */
typedef struct VoteNode* VoteAddress;
typedef struct VoteNode {
    Vote info;
    VoteAddress next;
} VoteNode;

/* ListVote (Singly Linked List) */
typedef struct {
    VoteAddress first;
    VoteAddress last;
} ListVote;

/* Membentuk ListVote kosong */
void CreateListVote(ListVote* lv);

/* Menambahkan vote ke akhir list */
void insertLastVote(Vote v);

/* Menghapus vote tertentu */
boolean deleteVote(const char* userID, VoteTargetType targetType, const char* targetID, Vote* deletedVote);

/* Mencari node vote tertentu */
VoteAddress getVoteNode(const char* userID, VoteTargetType targetType, const char* targetID);

/* Helper untuk update Karma & Count */
void applyVoteChanges(Post* post, Comment* comment, int karmaChange, int upvoteChange, int downvoteChange);

#endif