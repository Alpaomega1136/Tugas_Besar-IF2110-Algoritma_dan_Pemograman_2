#include "graph.h"

extern ListUser globalUsers;
extern GraphSocial globalSocialGraph;
extern User* currentUser; 

void createGraph(int userCount) {
    globalSocialGraph.userCount = userCount;
    for (int i = 0; i < MAX_USERS; i++) {
        for (int j = 0; j < MAX_USERS; j++) {
            globalSocialGraph.matrix[i][j] = false;
        }
    }
}

void addEdge(int followerIndex, int followingIndex) {
    if (followerIndex >= 0 && followerIndex < MAX_USERS &&
        followingIndex >= 0 && followingIndex < MAX_USERS) 
    {
        globalSocialGraph.matrix[followerIndex][followingIndex] = true;
    }
}

void removeEdge(int followerIndex, int followingIndex) {
    if (followerIndex >= 0 && followerIndex < MAX_USERS &&
        followingIndex >= 0 && followingIndex < MAX_USERS)
    {
        globalSocialGraph.matrix[followerIndex][followingIndex] = false;
    }
}

boolean isFollowing(int followerIndex, int followingIndex) {
    if (followerIndex >= 0 && followerIndex < MAX_USERS &&
        followingIndex >= 0 && followingIndex < MAX_USERS)
    {
        return globalSocialGraph.matrix[followerIndex][followingIndex];
    }
    return false;
}

int getFollowers(int userIndex, int* followersArray) {
    int count = 0;
    if (userIndex >= 0 && userIndex < MAX_USERS) {
        for (int i = 0; i < globalSocialGraph.userCount; i++) {
            if (globalSocialGraph.matrix[i][userIndex]) {
                followersArray[count] = i;
                count++;
            }
        }
    }
    return count;
}

int getFollowing(int userIndex, int* followingArray) {
    int count = 0;
    if (userIndex >= 0 && userIndex < MAX_USERS) {
        for (int j = 0; j < globalSocialGraph.userCount; j++) {
            if (globalSocialGraph.matrix[userIndex][j]) {
                followingArray[count] = j;
                count++;
            }
        }
    }
    return count;
}

/* Helper untuk mengecek pertemanan */
boolean checkIsFriend(int userIndex1, int userIndex2) {
    if (userIndex1 >= 0 && userIndex1 < MAX_USERS && userIndex2 >= 0 && userIndex2 < MAX_USERS){
        /* Berteman = Saling Follow */
        return globalSocialGraph.matrix[userIndex1][userIndex2] && globalSocialGraph.matrix[userIndex2][userIndex1];
    }
    return false;
}

int getConnectionScore(int userIndex1, int userIndex2){
    int score = 0;
    int max = globalSocialGraph.userCount;

    if (userIndex1 < 0 || userIndex1 >= max || userIndex2 < 0 || userIndex2 >= max) {
        return 0;
    }
    boolean isVisited[max];
    for(int i = 0; i < max; i++) isVisited[i] = false;

    // Teman Langsung (Depth 1): A -> B
    for (int i = 0; i < max; i++) {
        // Cek apakah A mutual B
        if (checkIsFriend(userIndex1, i)) {
            int nodeB = i;

            // Depth 2: A -> B -> Target
            // Apakah B mutual Target?
            if (checkIsFriend(userIndex2, nodeB) && !isVisited[nodeB]) {
                isVisited[nodeB] = true;
                score++;
            }

            // Depth 3: A -> B -> C -> Target
            // Cari teman dari B
            for (int j = 0; j < max; j++) {
                // Apakah B mutual C?
                if (checkIsFriend(nodeB, j)) {
                    int nodeC = j;
                    
                    // Apakah C follow Target?
                    if (checkIsFriend(nodeC, userIndex2) && !isVisited[nodeC]){
                        isVisited[nodeC] = true;
                        score++;
                    }
                }
            }
        }
    }
    return score;
}