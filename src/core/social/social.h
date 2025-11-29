#ifndef SOCIAL_H
#define SOCIAL_H

#include "../../adt/data/graph.h"
#include "core/pengguna/pengguna.h"

extern ListUser globalUsers;
extern GraphSocial globalSocialGraph;
extern User* currentUser; 

void handleFollower(Word* buffer, int word_count);

void handleFollowing(Word* buffer, int word_count);

void handleFollow(Word* buffer, int word_count);

void handleUnfollow(Word* buffer, int word_count);


#endif