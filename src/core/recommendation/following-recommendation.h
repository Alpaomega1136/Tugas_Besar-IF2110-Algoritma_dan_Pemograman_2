#ifndef FOLLOWING_RECOMMENDATION_H
#define FOLLOWING_RECOMMENDATION_H

#include "../../adt/boolean.h"
#include "../../adt/mesin/mesinkata.h"
#include "../../adt/data/graph.h"
#include "../../adt/data/user/list-user.h"
#include "../../core/pengguna/pengguna.h" 
#include "../../utils/string.h" 

/* * Menampilkan rekomendasi user untuk di-follow.
 * Menggunakan BFS depth 2-3 untuk mencari teman dari teman,
 * lalu diurutkan berdasarkan mutual connections.
 */
void showFollowingRecommendations(User *currUserNode);

#endif