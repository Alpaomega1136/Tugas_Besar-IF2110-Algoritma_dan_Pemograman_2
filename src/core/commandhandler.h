#ifndef __COMMANDHANDLER_H__
#define __COMMANDHANDLER_H__

#include <sys/stat.h>
#include "adt/mesin/mesinkata.h"
#include "adt/boolean.h"
#include "adt/data/heap/heap.h"
#include "utils/string.h"
#include "utils/TextUserInterface.h"
#include "database.h"
#include "core/pengguna/pengguna.h"
#include "core/profil/profil.h"
#include "core/social/social.h"
#include "core/vote/vote.h"
#include "core/comment/comment.h"
#include "core/post/post.h"
#include "core/recommendation/following-recommendation.h"
#include "utils/string.h"
#include "database.h"
#include "utils/trending-analysis.h"
#include "badapple.h"
#include "core/search/search.h"

typedef void (*CommandHandlerFunc)(Word* buffer, int word_count);

typedef struct {
    char* command_name;
    CommandHandlerFunc function;
} CommandMapping;

boolean processCommand(Word* buffer, int word_count);

#endif