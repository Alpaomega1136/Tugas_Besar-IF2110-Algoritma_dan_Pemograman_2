#ifndef SOCIAL_H
#define SOCIAL_H

#include "../adt/data/graph.h"
#include "../database.h"

ListUser globalUsers;
GraphSocial globalSocialGraph;
ListSubgroddit globalSubgroddits;
ListVote globalVotes;
User* currentUser; 

void handlerFollower(Word* buffer, int word_count);

void handlerFollower(Word* buffer, int word_count);

void handlerFollow(Word* buffer, int word_count);

void handlerUnfollow(Word* buffer, int word_count);

#endif