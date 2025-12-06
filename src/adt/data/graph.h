#ifndef __GRAPH_H__
#define __GRAPH_H__

#include "adt/boolean.h"
#include "user/list-user.h"
 

#define MAX_USERS 999 // Batas maksimum pengguna dalam graf sosial

typedef struct {
    boolean matrix[MAX_USERS][MAX_USERS];
    int userCount;
} GraphSocial;


void createGraph(int userCount);

// globalSocialGraph.matrix[followerIndex][followingIndex] = true
void addEdge(int followerIndex, int followingIndex);

/*
 * F.S. : globalSocialGraph.matrix[followerIndex][followingIndex] = false
 */
void removeEdge(int followerIndex, int followingIndex);

/*
 * Mengecek apakah 'followerIndex' mengikuti 'followingIndex'.
 * Untuk validasi UNFOLLOW dan tampilan PROFILE.
 * I.S. : g terdefinisi, index valid
 * F.S. : Mengembalikan true jika follow, false jika tidak.
 */
boolean isFollowing(int followerIndex, int followingIndex);

/*
 * Mengambil daftar semua 'followers' dari seorang user.
 * Untuk perintah FOLLOWERS.
 * I.S. : g terdefinisi, userIndex valid, 'followersArray' siap diisi
 * F.S. : 'followersArray' berisi semua INDEKS user yang mem-follow 'userIndex'.
 * Mengembalikan jumlah total followers.
 */
int getFollowers(int userIndex, int* followersArray);

/*
 * Mengambil daftar semua 'following' dari seorang user.
 * Untuk perintah FOLLOWINglobalSocialGraph.
 * I.Z. : g terdefinisi, userIndex valid, 'followingArray' siap diisi
 * F.S. : 'followingArray' berisi semua INDEKS user yang di-follow oleh 'userIndex'.
 * Mengembalikan jumlah total followinglobalSocialGraph.
 */
int getFollowing(int userIndex, int* followingArray);

/* * Menghitung skor koneksi (jumlah jalur) dari userIndex1 ke userIndex2.
 * Menghitung jalur dengan kedalaman 2 (A->B->Target) 
 * dan kedalaman 3 (A->B->C->Target).
 */
int getConnectionScore(int userIndex1, int userIndex2);

boolean checkIsFriend(int userIndex1, int userIndex2);

#endif