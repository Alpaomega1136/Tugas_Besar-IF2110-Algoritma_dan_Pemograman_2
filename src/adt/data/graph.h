#ifndef __GRAPH_H__
#define __GRAPH_H__

#include "adt/boolean.h"
#include "user/list-user.h"

#define MAX_USERS 999 // Batas maksimum pengguna dalam graf sosial

typedef struct {
    boolean matrix[MAX_USERS][MAX_USERS];
    int userCount;
} GraphSocial;


void CreateGraph(GraphSocial* g, int userCount);

// g.matrix[followerIndex][followingIndex] = true
void AddEdge(GraphSocial* g, int followerIndex, int followingIndex);

/*
 * F.S. : g.matrix[followerIndex][followingIndex] = false
 */
void RemoveEdge(GraphSocial* g, int followerIndex, int followingIndex);

/*
 * Mengecek apakah 'followerIndex' mengikuti 'followingIndex'.
 * Untuk validasi UNFOLLOW dan tampilan PROFILE.
 * I.S. : g terdefinisi, index valid
 * F.S. : Mengembalikan true jika follow, false jika tidak.
 */
boolean IsFollowing(GraphSocial* g, int followerIndex, int followingIndex);

/*
 * Mengambil daftar semua 'followers' dari seorang user.
 * Untuk perintah FOLLOWERS.
 * I.S. : g terdefinisi, userIndex valid, 'followersArray' siap diisi
 * F.S. : 'followersArray' berisi semua INDEKS user yang mem-follow 'userIndex'.
 * Mengembalikan jumlah total followers.
 */
int GetFollowers(GraphSocial* g, int userIndex, int* followersArray);

/*
 * Mengambil daftar semua 'following' dari seorang user.
 * Untuk perintah FOLLOWING.
 * I.Z. : g terdefinisi, userIndex valid, 'followingArray' siap diisi
 * F.S. : 'followingArray' berisi semua INDEKS user yang di-follow oleh 'userIndex'.
 * Mengembalikan jumlah total following.
 */
int GetFollowing(GraphSocial* g, int userIndex, int* followingArray);


#endif