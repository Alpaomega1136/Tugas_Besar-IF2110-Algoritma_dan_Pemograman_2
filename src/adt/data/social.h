#ifndef __SOCIAL_GRAPH_H__
#define __SOCIAL_GRAPH_H__

#include "adt/boolean.h"

#define MAX_USERS 100  // Batas maksimum pengguna dalam graf sosial

typedef struct {
    /*
     * Matriks Adjacency.
     * matrix[i][j] == true  berarti user di indeks 'i' FOLLOW user di indeks 'j'.
     * Ini adalah graf berarah (directed graph).
     */
    boolean matrix[MAX_USERS][MAX_USERS];
    
    /*
     * Jumlah pengguna aktif saat ini di dalam graf.
     * Digunakan untuk membatasi loop agar lebih efisien.
     */
    int userCount;
} GraphSocial;

/*
 * Menginisialisasi Graf.
 * I.S. : g sembarang
 * F.S. : g.userCount = userCount, dan semua elemen matrix bernilai 'false'.
 */
void CreateGraph(GraphSocial* g, int userCount);

/*
 * Menambahkan relasi "follow" (edge) baru.
 * Untuk perintah FOLLOW dan proses LOAD.
 * I.S. : g terdefinisi, index valid
 * F.S. : g.matrix[followerIndex][followingIndex] = true
 */
void AddFollowEdge(GraphSocial* g, int followerIndex, int followingIndex);

/*
 * Menghapus relasi "follow" (edge).
 * Untuk perintah UNFOLLOW.
 * I.S. : g terdefinisi, index valid
 * F.S. : g.matrix[followerIndex][followingIndex] = false
 */
void RemoveFollowEdge(GraphSocial* g, int followerIndex, int followingIndex);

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