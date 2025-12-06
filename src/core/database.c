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
======================================================================
            Fitur Keamanan File (Encryption & Decryption)
======================================================================
*/

// Helper membuka file 
FILE* openConfigFile(char* folderPath, char* fileName) {
    char filePath[300];
    conCatPath(filePath, folderPath, fileName);

    if (isEncryptionEnabled) {
        // Buat nama file temp: temp_user.csv
        char tempPath[300];
        char tempName[100];
        
        // Manual concat "temp_" + fileName
        int i = 0; char prefix[] = "temp_";
        while(prefix[i] != '\0') { tempName[i] = prefix[i]; i++; }
        int j = 0;
        while(fileName[j] != '\0') { tempName[i++] = fileName[j++]; }
        tempName[i] = '\0';

        conCatPath(tempPath, folderPath, tempName);

        // Dekripsi: Source (Encrypted) -> Dest (Temp Plain)
        encryptDecryptFile(filePath, tempPath);
        
        return fopen(tempPath, "r");
    } else {
        return fopen(filePath, "r");
    }
}

// Helper menutup file
void closeConfigFile(FILE* file, char* folderPath, char* fileName) {
    if (file != NULL) fclose(file);

    if (isEncryptionEnabled) {
        char tempPath[300];
        char tempName[100];
        
        // Reconstruct nama temp
        int i = 0; char prefix[] = "temp_";
        while(prefix[i] != '\0') { tempName[i] = prefix[i]; i++; }
        int j = 0;
        while(fileName[j] != '\0') { tempName[i++] = fileName[j++]; }
        tempName[i] = '\0';
        
        conCatPath(tempPath, folderPath, tempName);
        remove(tempPath); // Hapus file temp
    }
}

// ==========================================================
// FUNGSI UTAMA
// ==========================================================

void loadAllConfig(char* folderPath) {
    // Cek Penanda Keamanan security.conf
    loadSecurityConfig(folderPath);

    createListUser(&globalUsers);
    createGraph(MAX_USERS); 
    createListSubgroddit(&globalSubgroddits);
    CreateListVote(&globalVotes);

    loadUser(folderPath);
    loadSocial(folderPath);
    loadSubgroddit(folderPath);
    loadPost(folderPath);
    loadComment(folderPath);
    loadVoting(folderPath);

    if (isEncryptionEnabled) {
        char realPath[300]; 
        conCatPath(realPath, folderPath, "blacklist.csv");
        encryptDecryptFile(realPath, realPath);
    }

    loadBlacklist(folderPath); // Sekarang aman dibaca oleh content-mod.c

    if (isEncryptionEnabled) {
        char realPath[300]; 
        conCatPath(realPath, folderPath, "blacklist.csv");
        encryptDecryptFile(realPath, realPath); 
    }

    globalSocialGraph.userCount = NEFF(globalUsers); 
    rebuildUserProfileCount(&globalUsers, &globalSubgroddits, &globalSocialGraph);
}

void saveAllConfig(char* folderPath) {
    // 1. Simpan data (Plain Text terlebih dahulu)
    saveUser(folderPath);
    saveSocial(folderPath);
    saveSubgroddit(folderPath);
    savePost(folderPath);
    saveComment(folderPath);
    saveVoting(folderPath);
    saveBlacklist(folderPath);

    // 2. Tulis file konfigurasi keamanan (Menangani HASHING dan ENCRYPTION)
    // Fungsi ini akan otomatis menghapus security.conf jika keduanya OFF
    writeSecurityConfig(folderPath);

    // 3. Lakukan Enkripsi HANYA jika fitur enkripsi aktif
    if (isEncryptionEnabled) {
        char filePath[300];
        char* files[] = {
            "user.csv", "social.csv", "subgroddit.csv", 
            "post.csv", "comment.csv", "voting.csv", 
            "blacklist.csv" 
        };
        
        for(int i=0; i<7; i++){
            conCatPath(filePath, folderPath, files[i]);
            encryptDecryptFile(filePath, filePath); // Overwrite dengan data terenkripsi
        }
    }
}

// ==========================================================
// IMPLEMENTASI LOAD
// ==========================================================

static void loadUser(char* folderPath) {
    char filePath[200];
    FILE* file = openConfigFile(folderPath, "user.csv");
    if (file == NULL) {
        printf(COLOR_RED "Error: user.csv tidak ditemukan di %s.\n" COLOR_RESET, filePath);
        return;
    }
    
    START_FILE(file);

    // Lewati Header (5 kolom) -> ADV 5 kali
    for(int i=0; i<5; i++) ADVWORD_FILE();

    while (!EOP_FILE) {
        if (currentWordFile.Length == 0) break; 

        User newUser;
        // Kolom 1: ID (sudah ada di currentWordFile setelah loop header selesai dan ADVWORD dipanggil)
        // TAPI: Karena loop header memanggil ADVWORD 5 kali, currentWordFile SEKARANG berisi DATA PERTAMA (User ID).
        wordToCString(currentWordFile, USER_ID(&newUser));

        ADVWORD_FILE(); // Col 2: Username
        wordToCString(currentWordFile, USER_USERNAME(&newUser));

        ADVWORD_FILE(); // Col 3: Password (mungkin di-quote)
        wordToCString(currentWordFile, USER_PASSWORD(&newUser));

        ADVWORD_FILE(); // Col 4: Karma
        newUser.karma = wordToInteger(currentWordFile, 0);

        ADVWORD_FILE(); // Col 5: Created At
        wordToCString(currentWordFile, USER_CREATEDAT(&newUser));

        // Init counts
        USER_POSTCOUNT(&newUser) = 0;
        USER_COMMENTCOUNT(&newUser) = 0;
        USER_FOLLOWERSCOUNT(&newUser) = 0;
        USER_FOLLOWINGCOUNT(&newUser) = 0;

        insertLastUser(&globalUsers, newUser);
        
        ADVWORD_FILE(); // Pindah ke ID baris berikutnya
    }
    closeConfigFile(file, folderPath, "user.csv");
}

static void loadSocial(char* folderPath) {
    char filePath[200];
    FILE* file = openConfigFile(folderPath, "social.csv");
    if (file == NULL){
        printf(COLOR_RED "Error: social.csv tidak ditemukan di %s.\n" COLOR_RESET, filePath);
        return;
    }

    START_FILE(file);

    // Header: follower_id, following_id (2 kolom)
    ADVWORD_FILE(); ADVWORD_FILE(); 

    while (!EOP_FILE) {
        if (currentWordFile.Length == 0) break;

        char follower_id[20];
        wordToCString(currentWordFile, follower_id);

        ADVWORD_FILE();
        char following_id[20];
        wordToCString(currentWordFile, following_id);

        int followerIndex = searchUserId(globalUsers, follower_id);
        int followingIndex = searchUserId(globalUsers, following_id);

        if (followerIndex != -1 && followingIndex != -1) {
            addEdge(followerIndex, followingIndex);
        }
        
        ADVWORD_FILE(); 
    }
    closeConfigFile(file, folderPath, "social.csv");
}

static void loadSubgroddit(char* folderPath) {
    char filePath[200];
    FILE* file = openConfigFile(folderPath, "subgroddit.csv");
    if (file == NULL){
        printf(COLOR_RED "Error: subgroddit.csv tidak ditemukan di %s.\n" COLOR_RESET, filePath);
        return;
    }

    START_FILE(file);

    // Header: subgroddit_id, name (2 kolom)
    ADVWORD_FILE(); ADVWORD_FILE();

    while (!EOP_FILE) {
        if (currentWordFile.Length == 0) break;

        Subgroddit newSub;
        wordToCString(currentWordFile, newSub.subgroddit_id);
        
        ADVWORD_FILE();
        wordToCString(currentWordFile, newSub.name);

        createListPost(&(newSub.posts));
        insertSubgroddit(&globalSubgroddits, newSub);
        
        ADVWORD_FILE();
    }
    closeConfigFile(file, folderPath, "subgroddit.csv");
}

static void loadPost(char* folderPath) {
    char filePath[200];
    FILE* file = openConfigFile(folderPath, "post.csv");
    if (file == NULL){
        printf(COLOR_RED "Error: post.csv tidak ditemukan di %s.\n" COLOR_RESET, filePath);
        return;
    }

    START_FILE(file);

    // Header: post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes (8 kolom)
    for(int i=0; i<8; i++) ADVWORD_FILE();

    while (!EOP_FILE) {
        if (currentWordFile.Length == 0) break;

        Post newPost;
        wordToCString(currentWordFile, newPost.post_id);
        
        ADVWORD_FILE(); wordToCString(currentWordFile, newPost.subgroddit_id);
        ADVWORD_FILE(); wordToCString(currentWordFile, newPost.author_id);
        
        ADVWORD_FILE(); // Title (Aman dengan parser baru)
        wordToCString(currentWordFile, newPost.title);
        
        ADVWORD_FILE(); // Content (Aman dengan parser baru)
        wordToCString(currentWordFile, newPost.content);
        
        ADVWORD_FILE(); wordToCString(currentWordFile, newPost.created_at);
        
        ADVWORD_FILE(); newPost.upvotes = wordToInteger(currentWordFile, 0);
        ADVWORD_FILE(); newPost.downvotes = wordToInteger(currentWordFile, 0);
        
        newPost.comments = NULL;
        CreateCommentTree(&(newPost.comments));

        Subgroddit* s = getSubgrodditByID(&globalSubgroddits, newPost.subgroddit_id);
        if (s != NULL) {
            insertPost(&(s->posts), newPost);         
        }
        
        ADVWORD_FILE(); 
    }
    closeConfigFile(file, folderPath, "post.csv");
}

static void loadComment(char* folderPath) {
    char filePath[200];
    FILE* file = openConfigFile(folderPath, "comment.csv");
    if (file == NULL){
        printf(COLOR_RED "Error: comment.csv tidak ditemukan di %s.\n" COLOR_RESET, filePath);
        return;
    }

    START_FILE(file);
    
    // Header: comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes (7 kolom)
    for(int i=0; i<7; i++) ADVWORD_FILE();

    while (!EOP_FILE) {
        if (currentWordFile.Length == 0) break;

        Comment newComment;
        char post_id[20];
        int parent_id;

        newComment.comment_id = wordToInteger(currentWordFile, 0);
        ADVWORD_FILE(); wordToCString(currentWordFile, post_id);
        ADVWORD_FILE(); wordToCString(currentWordFile, newComment.author_id);
        ADVWORD_FILE(); parent_id = wordToInteger(currentWordFile, 0);
        
        ADVWORD_FILE(); // Content (Aman dengan parser baru)
        wordToCString(currentWordFile, newComment.content);
        
        ADVWORD_FILE(); newComment.upvotes = wordToInteger(currentWordFile, 0);
        ADVWORD_FILE(); newComment.downvotes = wordToInteger(currentWordFile, 0);

        Post* p = findPostGlobal(post_id);
        if (p != NULL) {
            TreeInsertComment(&(p->comments), newComment, parent_id);
        }
        
        ADVWORD_FILE(); 
    }
    closeConfigFile(file, folderPath, "comment.csv");
}

static void loadVoting(char* folderPath) {
    char filePath[200];
    FILE* file = openConfigFile(folderPath, "voting.csv");
    if (file == NULL){
        printf(COLOR_RED "Error: voting.csv tidak ditemukan di %s.\n" COLOR_RESET, filePath);
        return;
    }

    START_FILE(file);

    // Header: user_id,target_type,target_id,vote_type (4 kolom)
    for(int i=0; i<4; i++) ADVWORD_FILE();

    while (!EOP_FILE) {
        if (currentWordFile.Length == 0) break;

        Vote newVote;
        wordToCString(currentWordFile, newVote.userID);
        
        ADVWORD_FILE();
        if (wordStrCompare(currentWordFile, "POST")) newVote.targetType = VOTE_POST;
        else newVote.targetType = VOTE_COMMENT;
        
        ADVWORD_FILE();
        wordToCString(currentWordFile, newVote.targetID);

        ADVWORD_FILE();
        if (wordStrCompare(currentWordFile, "UPVOTE")) newVote.voteType = UPVOTE;
        else newVote.voteType = DOWNVOTE;

        insertLastVote(newVote);
        
        ADVWORD_FILE(); 
    }
    closeConfigFile(file, folderPath, "voting.csv");
}

// ==========================================================
// IMPLEMENTASI SAVE (UPDATED - Handling Quotes)
// ==========================================================

static void saveUser(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "user.csv");
    
    file = fopen(filePath, "w");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal membuat user.csv.\n" COLOR_RESET);
        return;
    }
    
    fprintf(file, "user_id,username,password,karma,created_at\n");
    
    for (int i = 0; i < NEFF(globalUsers); i++) {
        User u = globalUsers.buffer[i];
        // Password di-quote untuk keamanan koma
        fprintf(file, "%s,%s,\"%s\",%d,%s\n",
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
    if (file == NULL) return;
    
    fprintf(file, "user_id,following_id\n");
    
    for (int i = 0; i < globalSocialGraph.userCount; i++) {
        for (int j = 0; j < globalSocialGraph.userCount; j++) {
            if (globalSocialGraph.matrix[i][j]) {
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
    if (file == NULL) return;
    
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
    if (file == NULL) return;
    
    fprintf(file, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");
            
    SubgrodditAddress s = globalSubgroddits;
    while (s != NIL) {
        PostAddress p = INFO(s).posts;
        while (p != NIL) {
            // Title dan Content DI-QUOTE ("%s")
            fprintf(file, "%s,%s,%s,\"%s\",\"%s\",%s,%d,%d\n",
                INFO(p).post_id, INFO(p).subgroddit_id, INFO(p).author_id, 
                INFO(p).title, INFO(p).content, INFO(p).created_at, 
                INFO(p).upvotes, INFO(p).downvotes
            );
            p = NEXT(p);
        }
        s = NEXT(s);
    }
    fclose(file);
}

static void saveCommentRecursive(FILE* file, CommentTree node, char* post_id, int parent_id) {
    if (node == NULL) return;

    Comment c = node->data;
    // Content DI-QUOTE ("%s")
    fprintf(file, "%d,%s,%s,%d,\"%s\",%d,%d\n",
        c.comment_id, post_id, c.author_id, parent_id, 
        c.content, c.upvotes, c.downvotes
    );

    saveCommentRecursive(file, node->firstChild, post_id, c.comment_id);
    saveCommentRecursive(file, node->nextSibling, post_id, parent_id);
}

static void saveComment(char* folderPath) {
    char filePath[200];
    FILE* file;
    conCatPath(filePath, folderPath, "comment.csv");
    file = fopen(filePath, "w");
    if (file == NULL) return;
    
    fprintf(file, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");
    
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
    if (file == NULL) return;
    
    fprintf(file, "user_id,target_type,target_id,vote_type\n");

    VoteAddress p = globalVotes.first;
    while (p != NULL) {
        Vote v = p->info; 
        char* targetTypeStr = (v.targetType == VOTE_POST) ? "POST" : "COMMENT";
        char* voteTypeStr = (v.voteType == UPVOTE) ? "UPVOTE" : "DOWNVOTE";
        
        fprintf(file, "%s,%s,%s,%s\n",
            v.userID, targetTypeStr, v.targetID, voteTypeStr
        );
        p = p->next;
    }
    fclose(file);
}


