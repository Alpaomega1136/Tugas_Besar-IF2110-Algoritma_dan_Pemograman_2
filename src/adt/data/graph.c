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