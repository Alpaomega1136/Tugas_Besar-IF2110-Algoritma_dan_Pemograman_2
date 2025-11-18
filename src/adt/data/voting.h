/* File: voting.h */
/* Definisi ADT ListVote untuk menyimpan data voting */
/* ADT ini menggunakan implementasi List Dinamis */
#ifndef __VOTING_H__
#define __VOTING_H__

#include "adt/boolean.h"
#include <stdlib.h> 
#include <stdio.h> 

/* Tipe data enumerasi untuk jenis vote (UPVOTE/DOWNVOTE) */
typedef enum {
    UPVOTE,
    DOWNVOTE
} VoteType;

/* Tipe data enumerasi untuk target vote (POST/COMMENT) */
typedef enum {
    VOTE_POST,
    VOTE_COMMENT
} VoteTargetType;

/* * Definisi Tipe Data Vote
 * Menyimpan informasi satu entri vote, sesuai 'voting.csv'
 */
typedef struct {
    char user_id[10];           /* ID pengguna yang melakukan vote */
    VoteTargetType target_type; /* Tipe target (POST or COMMENT) */
    char target_id[10];         /* ID dari post ("P001") or comment ("3") */
    VoteType vote_type;         /* Jenis vote (UPVOTE or DOWNVOTE) */
} Vote;

/* ListVote (List Dinamis) untuk menyimpan semua data vote di memori */
typedef struct {
    Vote* buffer;       /* Pointer ke array data Vote */
    int length;         /* Jumlah vote yang tersimpan saat ini */
    int capacity;       /* Kapasistas maksimum buffer */
} ListVote;

/* I.S. : list sembarang, capacity > 0 
   F.S. : Terbentuk ListVote L kosong dengan kapasitas 'capacity'.
          list->buffer teralokasi, list->length = 0, list->capacity = capacity
*/
void CreateListVote(ListVote* list, int capacity);

/* I.S. : list terdefinisi, mungkin penuh
   F.S. : newVote ditambahkan ke elemen terakhir list. 
          list->length bertambah 1.
          (Asumsi list tidak penuh, atau implementasi resize jika diperlukan)
*/
void InsertVote(ListVote* list, Vote newVote);

#endif