#include "database.h"

// --- Definisi Variabel Global ---
ListUser globalUsers;
GraphSocial globalSocialGraph;
ListSubgroddit globalSubgroddits;
ListVote globalVotes;
User* currentUser = NULL;

// --- Prototipe Helper LOAD ---
static void loadUser(char* folderPath);
static void loadSocial(char* folderPath);
static void loadSubgroddit(char* folderPath);
static void loadPost(char* folderPath);
static void loadComment(char* folderPath);
static void loadVoting(char* folderPath);
// --- Prototipe Helper SAVE ---
static void saveUser(char* folderPath);
static void saveSocial(char* folderPath);
static void saveSubgroddit(char* folderPath);
static void savePost(char* folderPath);
static void saveCommentRecursive(FILE* file, CommentTree node, char* post_id, int parent_id); 
static void saveComment(char* folderPath);
static void saveVoting(char* folderPath);


// ==========================================================
// FUNGSI LOAD UTAMA
// ==========================================================
void loadAllConfig(char* folderPath) {
    // Inisialisasi ADT
    createListUser(&globalUsers);
    CreateGraph(&globalSocialGraph, 100);
    createListSubgroddit(&globalSubgroddits);
    CreateListVote(&globalVotes, 200);

    // Panggil Helper 
    loadUser(folderPath);       // 1. Butuh user untuk semua
    loadSocial(folderPath);     // 2. Butuh user
    loadSubgroddit(folderPath); // 3. Butuh sub untuk post
    loadPost(folderPath);       // 4. Butuh sub & user
    loadComment(folderPath);    // 5. Butuh post & user
    loadVoting(folderPath);     // 6. Butuh user, post, comment

    globalSocialGraph.userCount = NEFF(globalUsers); 

    rebuildUserProfileCount(&globalUsers, &globalSubgroddits, &globalSocialGraph);
    
    printf(COLOR_GREEN "Pemuatan berhasil.\n" COLOR_RESET);
}

void saveAllConfig(char* folderPath) {
    saveUser(folderPath);
    saveSocial(folderPath);
    saveSubgroddit(folderPath);
    savePost(folderPath);
    saveComment(folderPath);
    saveVoting(folderPath);

    printf(COLOR_GREEN "Penyimpanan telah berhasil.\n" COLOR_RESET, folderPath);
}

// ==========================================================
// IMPLEMENTASI HELPER LOAD
// ==========================================================

static void loadUser(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "user.csv");
    
    file = fopen(filePath, "r");
    if (file == NULL) {
        printf(COLOR_RED "Error: user.csv tidak ditemukan.\n" COLOR_RESET);
        return;
    }
    
    START_FILE(file);
    printf("  Memuat user.csv...\n");

    // Lewati 5 kolom header
    for (int i = 0; i < 5; i++) { ADVWORD_FILE(); }

    // Loop data
    while (!EOP_FILE) {
        User newUser;
        wordToCString(currentWordFile, USER_ID(&newUser));

        ADVWORD_FILE();
        wordToCString(currentWordFile, USER_USERNAME(&newUser));

        ADVWORD_FILE();
        wordToCString(currentWordFile, USER_PASSWORD(&newUser));

        ADVWORD_FILE();
        newUser.karma = wordToInteger(currentWordFile, 0);

        // Pakai ADVWORD_UNTIL_NEWLINE untuk kolom terakhir
        ADVWORD_UNTIL_NEWLINE(); 
        wordToCString(currentWordFile, USER_CREATEDAT(&newUser));

        int len = strLen(USER_CREATEDAT(&newUser));
        if (len > 0 && USER_CREATEDAT(&newUser)[len-1] == '\r') {
            USER_CREATEDAT(&newUser)[len-1] = '\0';
        }

        // Inisialisasi counter
        USER_POSTCOUNT(&newUser) = 0;
        USER_COMMENTCOUNT(&newUser) = 0;
        USER_FOLLOWERSCOUNT(&newUser) = 0;
        USER_FOLLOWINGCOUNT(&newUser) = 0;

        insertLastUser(&globalUsers, newUser);
        
        ADVWORD_FILE();
    }
    fclose(file);
}

// Helper untuk mencari indeks user berdasarkan ID string
static int findUserIndex(char* user_id) {
    for (int i = 0; i < NEFF(globalUsers); i++) {
        if (strCompare(USER_ID(&BUFFER(globalUsers)[i]), user_id)) {
            return i;
        }
    }
    return -1; // Tidak ditemukan
}

static void loadSocial(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "social.csv");
    
    file = fopen(filePath, "r");
    if (file == NULL) {
        printf(COLOR_RED "Error: social.csv tidak ditemukan.\n" COLOR_RESET);
        return;
    }

    START_FILE(file);
    printf("  Memuat social.csv...\n");

    // Lewati 2 kolom header
    ADVWORD_FILE(); ADVWORD_FILE(); 

    while (!EOP_FILE) {
        char follower_id[10];
        wordToCString(currentWordFile, follower_id);

        ADVWORD_UNTIL_NEWLINE();
        char following_id[10];
        wordToCString(currentWordFile, following_id);

        int len = strLen(following_id);
        if (len > 0 && following_id[len-1] == '\r') {
            following_id[len-1] = '\0';
        }

        // Ubah ID string ke Indeks integer
        int followerIndex = searchUserId(globalUsers, follower_id);
        int followingIndex = searchUserId(globalUsers, following_id);

        if (followerIndex != -1 && followingIndex != -1) {
            AddFollowEdge(&globalSocialGraph, followerIndex, followingIndex);
        }
        
        ADVWORD_FILE(); 
    }
    fclose(file);
}

static void loadSubgroddit(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "subgroddit.csv");
    
    file = fopen(filePath, "r");
    if (file == NULL) {
        printf(COLOR_RED "Error: subgroddit.csv tidak ditemukan.\n" COLOR_RESET);
        return;
    }

    START_FILE(file);
    printf("  Memuat subgroddit.csv...\n");

    // Lewati 2 kolom header
    ADVWORD_FILE(); ADVWORD_FILE();

    while (!EOP_FILE) {
        Subgroddit newSub;
        wordToCString(currentWordFile, newSub.subgroddit_id);
        
        ADVWORD_UNTIL_NEWLINE();
        wordToCString(currentWordFile, newSub.name);

        // PERBAIKAN: Hapus karakter \r jika ada
        int len = strLen(newSub.name);
        if (len > 0 && newSub.name[len-1] == '\r') {
            newSub.name[len-1] = '\0';
        }

        createListPost(&(newSub.posts));

        insertSubgroddit(&globalSubgroddits, newSub);
        
        ADVWORD_FILE();
    }
    fclose(file);
}

static void loadPost(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "post.csv");
    
    file = fopen(filePath, "r");
    if (file == NULL) {
        printf(COLOR_RED "Error: post.csv tidak ditemukan.\n" COLOR_RESET);
        return;
    }

    START_FILE(file);
    printf("  Memuat post.csv...\n");

    // Lewati 8 kolom header
    for (int i = 0; i < 8; i++) { ADVWORD_FILE(); }

    while (!EOP_FILE) {
        Post newPost;

        wordToCString(currentWordFile, newPost.post_id);
        ADVWORD_FILE();
        wordToCString(currentWordFile, newPost.subgroddit_id); // Simpan ID subgroddit
        ADVWORD_FILE();
        wordToCString(currentWordFile, newPost.author_id);
        ADVWORD_FILE();
        wordToCString(currentWordFile, newPost.title);
        ADVWORD_FILE();
        wordToCString(currentWordFile, newPost.content);
        ADVWORD_FILE();
        wordToCString(currentWordFile, newPost.created_at);
        ADVWORD_FILE();
        newPost.upvotes = wordToInteger(currentWordFile, 0);
        ADVWORD_UNTIL_NEWLINE();
        newPost.downvotes = wordToInteger(currentWordFile, 0);
        CreateCommentTree(&(newPost.comments));

        // Cari subgroddit yang sesuai
        Subgroddit* s = getSubgrodditByID(&globalSubgroddits, newPost.subgroddit_id);
        if (s != NULL) {
            insertPost(&(s->posts), newPost);         
        }
        
        ADVWORD_FILE();
        
    }
    fclose(file);
}

// Helper untuk mencari Post berdasarkan ID (di semua subgroddit)
static Post* findPostGlobal(char* post_id) {
    SubgrodditAddress p = globalSubgroddits;
    Post* post;
    while(p != NIL) {
        post = getPostByID(&INFO(p).posts, post_id);
        if (post != NIL) {
            return post;
        }
        p = NEXT(p);
    }
    return NIL;
}

static void loadComment(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "comment.csv");
    
    file = fopen(filePath, "r");
    if (file == NULL) {
        printf(COLOR_RED "Error: comment.csv tidak ditemukan.\n" COLOR_RESET);
        return;
    }

    START_FILE(file);
    printf("  Memuat comment.csv...\n");
    
    // Lewati 7 kolom header
    for (int i = 0; i < 7; i++) { ADVWORD_FILE(); }

    while (!EOP_FILE) {
        Comment newComment;
        char post_id[10];
        int parent_id;

        newComment.comment_id = wordToInteger(currentWordFile, 0);
        ADVWORD_FILE();
        wordToCString(currentWordFile, post_id);
        ADVWORD_FILE();
        wordToCString(currentWordFile, newComment.author_id);
        ADVWORD_FILE();
        parent_id = wordToInteger(currentWordFile, 0);
        ADVWORD_FILE();
        wordToCString(currentWordFile, newComment.content);
        ADVWORD_FILE();
        newComment.upvotes = wordToInteger(currentWordFile, 0);
        ADVWORD_UNTIL_NEWLINE();
        newComment.downvotes = wordToInteger(currentWordFile, 0);

        // Cari Post yang sesuai
        Post* p = findPostGlobal(post_id);
        if (p != NULL) {
            InsertComment(&(p->comments), newComment, parent_id);
        }
        
        ADVWORD_FILE();
    }
    fclose(file);
}

static void loadVoting(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "voting.csv");
    
    file = fopen(filePath, "r");
    if (file == NULL) {
        printf(COLOR_RED "Error: voting.csv tidak ditemukan.\n" COLOR_RESET);
        return;
    }

    START_FILE(file);
    printf("  Memuat voting.csv...\n");

    // Lewati 4 kolom header
    for (int i = 0; i < 4; i++) { ADVWORD_FILE(); }

    while (!EOP_FILE) {
        Vote newVote;
        wordToCString(currentWordFile, newVote.user_id);
        
        ADVWORD_FILE();
        if (wordStrCompare(currentWordFile, "POST")) {
            newVote.target_type = VOTE_POST;
        } else {
            newVote.target_type = VOTE_COMMENT;
        }
        
        ADVWORD_FILE();

        // menyalin dulu ke string
        char voteTypeStr[20];
        wordToCString(currentWordFile, voteTypeStr);

        int len = strLen(voteTypeStr);
        if (len > 0 && voteTypeStr[len-1] == '\r') {
            voteTypeStr[len-1] = '\0';
        }

        if (strCompare(voteTypeStr, "UPVOTE")) {
            newVote.vote_type = UPVOTE;
        } else {
            newVote.vote_type = DOWNVOTE;
        }

        InsertVote(&globalVotes, newVote);
        
        ADVWORD_FILE();
    }
    fclose(file);
}

// ==========================================================
// IMPLEMENTASI HELPER SAVE
// ==========================================================

static void saveUser(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "user.csv");
    
    file = fopen(filePath, "w");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal membuat user.csv untuk SAVE.\n" COLOR_RESET);
        return;
    }
    
    printf("  Menyimpan user.csv...\n");
    fprintf(file, "user_id,username,password,karma,created_at\n");
    
    // Loop data dari memori (variabel global)
    for (int i = 0; i < NEFF(globalUsers); i++) {
        User u = globalUsers.buffer[i];
        fprintf(file, "%s,%s,%s,%d,%s\n",
            USER_ID(&u), USER_USERNAME(&u), USER_PASSWORD(&u), USER_KARMA(&u), USER_CREATEDAT(&u)
        );
    }
    fclose(file);
}

static void saveSocial(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "social.csv");
    
    file = fopen(filePath, "w");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal membuat social.csv untuk SAVE.\n" COLOR_RESET);
        return;
    }
    
    printf("  Menyimpan social.csv...\n");
    fprintf(file, "follower_id,following_id\n");
    
    // Loop matriks graph
    for (int i = 0; i < globalSocialGraph.userCount; i++) {
        for (int j = 0; j < globalSocialGraph.userCount; j++) {
            // Jika user 'i' follow user 'j'
            if (globalSocialGraph.matrix[i][j]) {
                // Ambil ID string dari indeks
                char* follower_id = USER_ID(&BUFFER(globalUsers)[i]);
                char* following_id = USER_ID(&BUFFER(globalUsers)[j]);
                fprintf(file, "%s,%s\n", follower_id, following_id);
            }
        }
    }
    fclose(file);
}

static void saveSubgroddit(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "subgroddit.csv");
    
    file = fopen(filePath, "w");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal membuat subgroddit.csv untuk SAVE.\n" COLOR_RESET);
        return;
    }
    
    printf("  Menyimpan subgroddit.csv...\n");
    fprintf(file, "subgroddit_id,name\n");
    

    
    SubgrodditAddress s = globalSubgroddits;
    while (s != NIL) {
        fprintf(file, "%s,%s\n", INFO(s).subgroddit_id, INFO(s).name);
        s = NEXT(s);
    }
    fclose(file);
}

static void savePost(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "post.csv");
    
    file = fopen(filePath, "w");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal membuat post.csv untuk SAVE.\n" COLOR_RESET);
        return;
    }
    
    printf("  Menyimpan post.csv...\n");
    fprintf(file, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");
            
    // Loop ganda: (setiap subgroddit, lalu setiap post di dalamnya)
    SubgrodditAddress s = globalSubgroddits;
    while (s != NIL) {
        PostAddress p = INFO(s).posts;
        while (p != NIL) {
            fprintf(file, "%s,%s,%s,%s,%s,%s,%d,%d\n",
                INFO(p).post_id, INFO(p).subgroddit_id, INFO(p).author_id, INFO(p).title, 
                INFO(p).content, INFO(p).created_at, INFO(p).upvotes, INFO(p).downvotes
            );
            p = NEXT(p);
        }
        s = NEXT(s);
    }
    fclose(file);
}

/* Helper rekursif untuk save_Comment */
static void saveCommentRecursive(FILE* file, CommentTree node, char* post_id, int parent_id) {
    if (node == NULL) {
        return; // Basis
    }

    // 1. Proses node saat ini
    Comment c = node->data;
    fprintf(file, "%d,%s,%s,%d,%s,%d,%d\n",
        c.comment_id,
        post_id,
        c.author_id,
        parent_id, // 'parent_id' didapat dari pemanggil
        c.content,
        c.upvotes,
        c.downvotes
    );

    // 2. Rekursif ke anak (firstChild)
    // Parent dari anak adalah node saat ini (c.comment_id)
    saveCommentRecursive(file, node->firstChild, post_id, c.comment_id);

    // 3. Rekursif ke saudara (nextSibling)
    // Parent dari saudara sama dengan parent dari node ini
    saveCommentRecursive(file, node->nextSibling, post_id, parent_id);
}

static void saveComment(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "comment.csv");
    
    file = fopen(filePath, "w");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal membuat comment.csv untuk SAVE.\n" COLOR_RESET);
        return;
    }
    
    printf("  Menyimpan comment.csv...\n");
    fprintf(file, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");
    
    // Loop ganda (semua sub, semua post)
    SubgrodditAddress s = globalSubgroddits;
    while (s != NIL) {
        PostAddress p = INFO(s).posts;
        while (p != NIL) {
            saveCommentRecursive(file, INFO(p).comments, INFO(p).post_id, -1);
            p = NEXT(p);
        }
        s = NEXT(s);
    }
    fclose(file);
}

static void saveVoting(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "voting.csv");
    
    file = fopen(filePath, "w");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal membuat voting.csv untuk SAVE.\n" COLOR_RESET);
        return;
    }
    
    printf("  Menyimpan voting.csv...\n");
    fprintf(file, "user_id,target_type,target_id,vote_type\n");

    for (int i = 0; i < globalVotes.length; i++) {
        Vote v = globalVotes.buffer[i];
        
        // Konversi enum kembali ke string
        char* targetTypeStr = (v.target_type == VOTE_POST) ? "POST" : "COMMENT";
        char* voteTypeStr = (v.vote_type == UPVOTE) ? "UPVOTE" : "DOWNVOTE";
        
        fprintf(file, "%s,%s,%s,%s\n",
            v.user_id, targetTypeStr, v.target_id, voteTypeStr
        );
    }
    fclose(file);
}