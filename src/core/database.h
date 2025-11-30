#ifndef __DATABASE_H__
#define __DATABASE_H__
#include "adt/mesin/mesinfile.h"
#include "utils/string.h" 
#include "utils/TextUserInterface.h"
#include "utils/content-mod.h"
#include <stdio.h> 
// ADT yang digunakan
#include "adt/data/user/list-user.h"
#include "adt/data/graph.h"
#include "adt/data/subgroddit.h"
#include "adt/data/voting.h"
#include "adt/data/commenting.h"
#include "utils/security.h"
#include "core/profil/profil.h"

extern ListUser globalUsers;
extern GraphSocial globalSocialGraph;
extern ListSubgroddit globalSubgroddits;
extern CommentTree globalComments;
extern ListVote globalVotes;
extern User* currentUser; 

Post* findPostGlobal(char* post_id);

void loadAllConfig(char* folderPath);

void saveAllConfig(char* folderPath);

#endif