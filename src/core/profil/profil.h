#ifndef PROFIL_H
#define PROFIL_H

#include "adt/boolean.h"
#include "adt/data/user/list-user.h"
#include "adt/data/graph.h"
#include "adt/data/post.h"
#include "adt/data/commenting.h"
#include "adt/data/subgroddit.h"
#include "utils/string.h"
#include "utils/TextUserInterface.h"
#include "core/pengguna/pengguna.h"

/*
 * Menjalankan perintah profile
 *
 * Jika userTarget tidak ditemukan, tampilkan pesan bahwa user tersebut tidak ada
 * Jika userTarget ditemukan, tampilkan beberapa informasi berikut :
 * - User profile (username)
 * - ID pengguna
 * - karma
 * - account created at
 * - post count
 * - comment count
 * - follower count
 * - following count
 * - status mengikuti (mengikuti / tidak)
 * - 3 post terbaru pengguna tersebut
*/
void profile(LoginState *loginState, ListUser *l, GraphSocial *g, ListSubgroddit *s, char* usernameTarget);

/* Membandingkan waktu akun created at untuk mengambil post terbaru 
   - return 1 jika time 1 > time 2, -1 jika time 1 < time 2, dan 0 jika time 1 = time 2 */
int timeCompare(char* time1, char* time2);

/* Melakukan bubble sort pada 3 post */
void sortThreeLatest(Post out[3], int count);

/* Ambil 3 post terbaru user */
void getThreeLatestPosts(ListSubgroddit *s, char *userId, Post out[3], int *count);

/* Mengubah jumlah commentCount dengan traverse comment tree */
void countCommentsInTree(CommentTree root, ListUser *l);

/* Mengubah postCount pada atribut user */
void rebuildPostCount(ListUser *l, ListSubgroddit *s);

/* Mengubah commentCount dengan traverse semua post (yang terdiri dari comment tree) */
void rebuildCommentCount(ListUser *l, ListSubgroddit *s);

/* Mengubah following dan followers count pada atribut user */
void rebuildFollowCount(ListUser *l, GraphSocial *g);

/* Digunakan saat load csv untuk rebuild count (postCount, commentCount, following, dan followers count) */
void rebuildUserProfileCount(ListUser *l, ListSubgroddit *s, GraphSocial *g);

#endif