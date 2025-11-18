#include "social.h"

void CreateGraph(GraphSocial* g, int userCount) {
    g->userCount = userCount;
    for (int i = 0; i < MAX_USERS; i++) {
        for (int j = 0; j < MAX_USERS; j++) {
            g->matrix[i][j] = false;
        }
    }
}

void AddFollowEdge(GraphSocial* g, int followerIndex, int followingIndex) {
    if (followerIndex >= 0 && followerIndex < MAX_USERS &&
        followingIndex >= 0 && followingIndex < MAX_USERS) 
    {
        g->matrix[followerIndex][followingIndex] = true;
    }
}

void RemoveFollowEdge(GraphSocial* g, int followerIndex, int followingIndex) {
    if (followerIndex >= 0 && followerIndex < MAX_USERS &&
        followingIndex >= 0 && followingIndex < MAX_USERS)
    {
        g->matrix[followerIndex][followingIndex] = false;
    }
}

boolean IsFollowing(GraphSocial* g, int followerIndex, int followingIndex) {
    if (followerIndex >= 0 && followerIndex < MAX_USERS &&
        followingIndex >= 0 && followingIndex < MAX_USERS)
    {
        return g->matrix[followerIndex][followingIndex];
    }
    return false;
}

int GetFollowers(GraphSocial* g, int userIndex, int* followersArray) {
    int count = 0;
    if (userIndex >= 0 && userIndex < MAX_USERS) {
        for (int i = 0; i < g->userCount; i++) {
            if (g->matrix[i][userIndex]) {
                followersArray[count] = i;
                count++;
            }
        }
    }
    return count;
}

int GetFollowing(GraphSocial* g, int userIndex, int* followingArray) {
    int count = 0;
    if (userIndex >= 0 && userIndex < MAX_USERS) {
        for (int j = 0; j < g->userCount; j++) {
            if (g->matrix[userIndex][j]) {
                followingArray[count] = j;
                count++;
            }
        }
    }
    return count;
}