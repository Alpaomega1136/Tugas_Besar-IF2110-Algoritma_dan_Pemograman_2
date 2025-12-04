#include <stdio.h>
#include <stdlib.h>
#include "following-recommendation.h"

extern ListUser globalUsers;
extern GraphSocial globalSocialGraph;

/* === STRUKTUR DATA LOKAL === */

/* Untuk menyimpan kandidat rekomendasi */
typedef struct {
    int userIndex;
    int mutualCount;
} Candidate;

/* Queue untuk BFS */
typedef struct {
    int userIndex;
    int depth;
} ListBFS;

// === HELPER === 

/* * Mengurutkan kandidat dari mutualCount TERBESAR ke TERKECIL.
 * Algoritma: INSERTION SORT
 */
void sortCandidates(Candidate candidates[], int count) {
    int i, j;
    Candidate key;

    for (i = 1; i < count; i++) {
        key = candidates[i];
        j = i - 1;

        /* Pindahkan elemen yang mutualCount-nya LEBIH KECIL dari key
           ke posisi satu langkah di depannya (geser ke kanan).
           Ini akan membuat elemen besar tetap di kiri (awal array). */
        while (j >= 0 && candidates[j].mutualCount < key.mutualCount) {
            candidates[j + 1] = candidates[j];
            j = j - 1;
        }
        candidates[j + 1] = key;
    }
}

/* === FITUR === */

void showFollowingRecommendations(User *currUserNode) {
    int currentUserIndex = extractIDNumber(USER_ID(currUserNode)) - 1; 
    int totalUsers = globalSocialGraph.userCount;

    // visited array: untuk menandai node yang sudah masuk trail agar tidak looping
    boolean visited[MAX_USERS]; 
    for(int i = 0; i < MAX_USERS; i++) visited[i] = false;

    // Queue untuk BFS
    ListBFS trail[MAX_USERS * MAX_USERS]; // Ukuran aman
    int head = 0;
    int tail = 0;

    // Masukkan user saat ini ke trail (Level 0)
    trail[tail].userIndex = currentUserIndex;
    trail[tail].depth = 0;
    tail++;
    visited[currentUserIndex] = true;

    // Array penanda apakah user 'i' masuk daftar kandidat
    boolean isCandidate[MAX_USERS];
    for(int i = 0; i < MAX_USERS; i++) isCandidate[i] = false;

    /* BFS (Maksimum kedalaman 3) */
    while (head < tail) {
        ListBFS current = trail[head];
        head++;

        if (current.depth >= 3) {
            continue;
        }

        // Ambil daftar orang yang di-follow oleh user saat ini
        int followingList[MAX_USERS];
        int followingCount = getFollowing(current.userIndex, followingList);

        for (int i = 0; i < followingCount; i++) {
            int neighborIndex = followingList[i];

            if (!visited[neighborIndex] && checkIsFriend(neighborIndex, current.userIndex)) {
                visited[neighborIndex] = true;
                
                trail[tail].userIndex = neighborIndex;
                trail[tail].depth = current.depth + 1;
                tail++;

                int neighborDepth = current.depth + 1;
                
                if (neighborDepth >= 2 && neighborDepth <= 3) {
                    
                    // Syarat Rekomendasi: 
                    // 1. Belum di-follow oleh currentUser secara langsung
                    // 2. Bukan currentUser sendiri
                    if (!isFollowing(currentUserIndex, neighborIndex)) {
                        isCandidate[neighborIndex] = true;
                    }
                }
            }
        }
    }

    /* Kumpulkan dan Ranking Kandidat */
    Candidate candidates[MAX_USERS];
    int candidateCount = 0;

    for (int i = 0; i < totalUsers; i++){
        if (isCandidate[i]) {
            printf("%d ", i);
            candidates[candidateCount].userIndex = i;
            // Hitung skor mutual friends
            candidates[candidateCount].mutualCount = getConnectionScore(currentUserIndex, i);
            
            candidateCount++;
        }
    }printf("\n");

    if (candidateCount > 0){
        sortCandidates(candidates, candidateCount);
    }

    /* Tampilkan Output (Top 10) */
    printf(COLOR_BLUE "\n═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
    printf(COLOR_MAGENTA "Rekomendasi Teman untuk %s:\n" COLOR_MAGENTA, USER_USERNAME(currUserNode));
    printf(COLOR_BLUE "═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);

    if (candidateCount == 0) {
        printf(COLOR_MAGENTA "Tidak ada rekomendasi teman saat ini.\n" COLOR_RESET);
    } else {
        int limit = (candidateCount < 10) ? candidateCount : 10;
        
        for (int i = 0; i < limit; i++) {
            int uIdx = candidates[i].userIndex;
            int mutuals = candidates[i].mutualCount;
            User *u = &globalUsers.buffer[uIdx];

            printf(COLOR_CYAN "%d. %s (Mutual Friends: %d)\n" COLOR_RESET, (i + 1), u->username, mutuals);
        }
    }
    printf(COLOR_BLUE "\n═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
}