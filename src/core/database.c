#include "database.h"

/* Variabel Global */
ListUser globalUsers;
GraphSocial globalSocialGraph;
ListSubgroddit globalSubgroddits;
CommentTree globalComments;
ListVote globalVotes;
User* currentUser = NULL;

// --- Fungsi LOAD masing masing .csv ---
static void loadUser(char* folderPath);
static void loadSocial(char* folderPath);
static void loadSubgroddit(char* folderPath);
static void loadPost(char* folderPath);
static void loadComment(char* folderPath);
static void loadVoting(char* folderPath);

// --- Fungsi SAVE masing masing .csv ---
static void saveUser(char* folderPath);
static void saveSocial(char* folderPath);
static void saveSubgroddit(char* folderPath);
static void savePost(char* folderPath);
static void saveCommentRecursive(FILE* file, CommentTree node, char* post_id, int parent_id); 
static void saveComment(char* folderPath);
static void saveVoting(char* folderPath);

// Helper mencari Post Global
Post* findPostGlobal(char* post_id) {
    SubgrodditAddress p = globalSubgroddits;
    Post* post;
    while(p != NIL) {
        post = getPostByID(&(INFO(p).posts), post_id);
        if (post != NIL) {
            return post;
        }
        p = NEXT(p);
    }
    return NIL;
}

/*
