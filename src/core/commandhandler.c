#include "commandhandler.h"

extern ListUser globalUsers;
extern GraphSocial globalSocialGraph;
extern ListSubgroddit globalSubgroddits;
extern ListVote globalVotes;
extern User* currentUser;
extern boolean isHashingEnabled; 

const char* CONFIG_BASE_PATH = "Data";

static void handleSave(Word* buffer, int wordCount) {
    delay(1000);
    if (wordCount != 1) {
        printf(COLOR_RED "Perintah salah. Gunakan: SAVE;\n" COLOR_RESET);
        return;
    }
    char folderName[200];
    char fullPath[250];
    printf("Masukkan nama folder penyimpanan: ");

    readLineWords(folderName);
    
    if (folderName[0] == '\0') {
        printf(COLOR_RED "Nama folder tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    
    conCatPath(fullPath, CONFIG_BASE_PATH, folderName);

    struct stat st = {0};
    if (stat(fullPath, &st) == -1) {
        printf(COLOR_MAGENTA"\nBelum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n"COLOR_RESET, folderName, folderName);
        printf(COLOR_GRAY"Mohon tunggu"); slowPrint(". . .", 100);
        
        // mkdir didefinisikan di sys/stat.h
        #ifdef _WIN32
            mkdir(fullPath);
        #else 
            mkdir(fullPath, 0777); 
        #endif

        slowPrint("1 . . .", 500);saveAllConfig(fullPath);slowPrint("2 . . .", 500);slowPrint("3 . . ."COLOR_RESET, 500);
        printf(COLOR_GREEN"%s sudah berhasil dibuat.\n"COLOR_RESET, folderName);
    }
    printf(COLOR_GRAY"\nAnda akan melakukan penyimpanan di %s.\n", folderName);
    printf("Mohon tunggu"); slowPrint(". . .", 100);
    slowPrint("1 . . .", 500);saveAllConfig(fullPath);slowPrint("2 . . .", 500);slowPrint("3 . . ."COLOR_RESET, 500); 
    printf(COLOR_GREEN"Penyimpanan telah berhasil dilakukan!\n"COLOR_RESET);
    return;
}

static void handleLoad(Word* buffer, int wordCount) {
    delay(1000);
    if (wordCount != 1) {
        printf(COLOR_RED "Perintah salah. Gunakan: LOAD;\n" COLOR_RESET);
        return;
    }
    if (currentUser != NULL) {
        printf(COLOR_RED "Anda harus keluar terlebih dahulu untuk melakukan perintah ini.\n" COLOR_RESET);
        return;
    }
    
    char folderName[200];
    char fullPath[250];
    printf("Masukkan nama folder yang hendak dimuat: ");
    readLineWords(folderName);

    if (strLen(folderName) == 0) {
        printf(COLOR_RED "Nama folder tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    conCatPath(fullPath, CONFIG_BASE_PATH, folderName);
    struct stat st = {0};
    if (stat(fullPath, &st) == -1) {
        printf(COLOR_RED "Tidak ada folder yang dimaksud!\n" COLOR_RESET);
        return;
    }
    
    printf(COLOR_GRAY"\nAnda akan melakukan pemuatan dari %s.\n", folderName);
    printf("Mohon tunggu"); slowPrint(". . .", 100);
    slowPrint("1 . . .", 500);loadAllConfig(fullPath);slowPrint("2 . . .", 500);slowPrint("3 . . ."COLOR_RESET, 500); 
    printf(COLOR_GREEN"Pemuatan selesai!\n"COLOR_RESET);
    return;
}

void handleCreateSubgroddit(Word* buffer, int wordCount) {
    
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    delay(1000);
    if (wordCount != 2) {
        printf(COLOR_RED "Perintah salah. Gunakan: CREATE_SUBGRODDIT [NAME];\n" COLOR_RESET);
        return;
    }
    
    if (buffer[1].TabWord[0] =='\0') {
        printf(COLOR_RED "Nama Subgroddit tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    if (!(buffer[1].TabWord[0] =='r' && buffer[1].TabWord[1] =='/')) {
        printf(COLOR_RED "Nama Subgroddit harus dimulai dengan r/.\n" COLOR_RESET);
        return;
    }
    
    if (strLen(buffer[1].TabWord) < 3) {
        printf(COLOR_RED "Nama Subgroddit tidak dapat hanya r/.\n" COLOR_RESET);
        return;
    }

    if (strLen(buffer[1].TabWord) > 255) {
        printf(COLOR_RED "Nama Subgroddit hanya dapat memiliki maksimal 255 karakter.\n" COLOR_RESET);
        return;
    }

    if (getSubgrodditByName(&globalSubgroddits, buffer[1].TabWord) != NULL) {
        printf(COLOR_RED "Subgroddit %s tersebut sudah ada!\n" COLOR_RESET, buffer[1].TabWord);
        printf(COLOR_RED "Gunakan nama lain untuk Subgroddit baru.\n" COLOR_RESET);
        return;
    }
    
    
    addNewSubgroddit(&globalSubgroddits, buffer[1].TabWord);
    printf(COLOR_GREEN "Subgroddit %s berhasil dibuat!\n" COLOR_RESET, buffer[1].TabWord);
    printf(COLOR_GREEN "Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n" COLOR_RESET);
    return;
}

void handleShowSubgroddits(Word* buffer, int wordCount) {
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    displaySubgrodditNames(&globalSubgroddits);
}

static void handleRegister(Word* buffer, int wordCount){
    delay(1000);
    if(wordCount != 1){
        printf(COLOR_RED "Perintah salah. Gunakan: REGISTER.\n" COLOR_RESET);
        return;
    }

    registerUser(&globalUsers, &loginState);
}

static void handleLogin(Word* buffer, int wordCount){
    delay(1000);
    if(wordCount != 1){
        printf(COLOR_RED "Perintah salah. Gunakan: LOGIN.\n" COLOR_RESET);
        return;
    }

    loginUser(&globalUsers, &loginState);
}

static void handleLogout(Word* buffer, int wordCount){
    delay(1000);
    if(wordCount != 1){
        printf(COLOR_RED "Perintah salah. Gunakan: LOGOUT.\n" COLOR_RESET);
        return;
    }

    logoutUser(&loginState);
}

static void handleProfile(Word* buffer, int wordCount){
    delay(1000);
    if (wordCount != 2) {
        printf(COLOR_RED "Perintah salah. Gunakan: PROFILE [NAMA];\n" COLOR_RESET);
        return;
    }

    if (buffer[1].TabWord[0] =='\0') {
        printf(COLOR_RED "Nama pengguna tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    if (strLen(buffer[1].TabWord) > 255) {
        printf(COLOR_RED "Nama pengguna hanya dapat memiliki maksimal 255 karakter.\n" COLOR_RESET);
        return;
    }

    profile(&loginState, &globalUsers, &globalSocialGraph, &globalSubgroddits, buffer[1].TabWord);
}

void handleViewSubgroddit(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 4) {
        printf(COLOR_RED "Perintah salah. Gunakan: VIEW_SUBGRODDIT [NAME] [MODE] [ORDER];\n" COLOR_RESET);
        return;
    }

    if (!(strCompareSensitive(buffer[2].TabWord, "HOT") || strCompareSensitive(buffer[2].TabWord, "NEW"))) {
        printf(COLOR_RED "Mode %s tidak dikenali!\n" COLOR_RESET, buffer[2].TabWord);
        printf(COLOR_RED "Gunakan HOT atau NEW sebagai mode yang valid.\n" COLOR_RESET);
        return;
    }

    if (!(strCompareSensitive(buffer[3].TabWord, "INCR") || strCompareSensitive(buffer[3].TabWord, "DECR"))) {
        printf(COLOR_RED "Pengurutan %s tidak dikenali!\n" COLOR_RESET, buffer[3].TabWord);
        printf(COLOR_RED "Gunakan INCR atau DECR sebagai pengurutan yang valid.\n" COLOR_RESET);
        return;
    }
    Subgroddit* s = getSubgrodditByName(&globalSubgroddits, buffer[1].TabWord);
    if (s == NULL) {
        printf(COLOR_RED "Subgroddit %s belum ditemukan.\n" COLOR_RESET, buffer[1].TabWord);
        printf(COLOR_YELLOW "Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n" COLOR_RESET);
        return;
    }
    boolean hot = strCompareSensitive(buffer[2].TabWord, "HOT");
    boolean asc = strCompareSensitive(buffer[3].TabWord, "INCR");

    displayPostsInSubgroddit(s, &globalUsers, &loginState, hot, asc);
}

void handleUpComment(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 3) {
        printf(COLOR_RED "Perintah salah. Gunakan: UPVOTE_COMMENT [POST_ID] [COMMENT_ID]\n" COLOR_RESET);
        return;
    }

    // Cek jumlah masukan user
    boolean a = true;
    // validasiAwal(wordCount, &a); // Pastikan fungsi ini ada atau gunakan logika manual
    if (!a) return;
    if (wordCount < 3) {
        printf(COLOR_RED "Format salah. Gunakan: UPVOTE_COMMENT <POST_ID> <COMMENT_ID>;\n" COLOR_RESET);
        return;
    }

    char postID[10]; 
    char commentID[10];
    wordToCString(buffer[1], postID);
    wordToCString(buffer[2], commentID);
    int comID = strToInt(commentID);

    // mencari post berdasarkan ID
    Post* p = findPostGlobal(postID);
    if(p == NULL){
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan!\n" COLOR_RESET, postID);
        return;
    }

    // mencari apakah ada comment yang sama dalam post itu
    if(TreeSearchNode(p->comments, comID) == NULL){
        printf(COLOR_RED "Komentar #%s tidak ditemukan pada post [%s]!\n" COLOR_RESET, commentID, postID);
        return;
    }

    Vote V;
    strCopy(V.userID, currentUser->userId); 
    strCopy(V.targetID, commentID);
    V.targetType = VOTE_COMMENT;
    V.voteType = UPVOTE;

    insertVote(V, postID);
}

void handleDownComment(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 3) {
        printf(COLOR_RED "Perintah salah. Gunakan: DOWNVOTE_COMMENT [POST_ID] [COMMENT_ID]\n" COLOR_RESET);
        return;
    }

    boolean a = true;
    // validasiAwal(wordCount, &a);
    if (!a) return;
    if (wordCount < 3) {
        printf(COLOR_RED "Format salah. Gunakan: DOWNVOTE_COMMENT <POST_ID> <COMMENT_ID>;\n" COLOR_RESET);
        return;
    }

    char postID[10]; 
    char commentID[10];
    wordToCString(buffer[1], postID);
    wordToCString(buffer[2], commentID);
    int comID = strToInt(commentID);

    // mencari post berdasarkan ID
    Post* p = findPostGlobal(postID);
    if(p == NULL){
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan!\n" COLOR_RESET, postID);
        return;
    }

    // mencari apakah ada comment yang sama dalam post itu
    if(TreeSearchNode(p->comments, comID) == NULL){
        printf(COLOR_RED "Komentar #%s tidak ditemukan pada post [%s]!\n" COLOR_RESET, commentID, postID);
        return;
    }

    Vote V;
    strCopy(V.userID, currentUser->userId);
    strCopy(V.targetID, commentID);
    V.targetType = VOTE_COMMENT;
    V.voteType = DOWNVOTE;

    insertVote(V, postID);
}

void handleUndoComment(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 3) {
        printf(COLOR_RED "Perintah salah. Gunakan: UNDO_VOTE_COMMENT [POST_ID] [COMMENT_ID]\n" COLOR_RESET);
        return;
    }

    boolean a = true;
    // validasiAwal(wordCount, &a);
    if (!a) return;
    if (wordCount < 3) {
        printf(COLOR_RED "Format salah. Gunakan: UNDO_VOTE_COMMENT <POST_ID> <COMMENT_ID>;\n" COLOR_RESET);
        return;
    }

    char postID[10]; 
    char commentID[10];
    wordToCString(buffer[1], postID);
    wordToCString(buffer[2], commentID);
    int comID = strToInt(commentID);
    
    // mencari post berdasarkan ID
    Post* p = findPostGlobal(postID);
    if(p == NULL){
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan!\n" COLOR_RESET, postID);
        return;
    }

    // mencari apakah ada comment yang sama dalam post itu
    if(TreeSearchNode(p->comments, comID) == NULL){
        printf(COLOR_RED "Komentar #%s tidak ditemukan pada post [%s]!\n" COLOR_RESET, commentID, postID);
        return;
    }

    VoteTargetType type = VOTE_COMMENT;
    undoVote(type, commentID, postID);
}

void handleUpPost(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 2) {
        printf(COLOR_RED "Perintah salah. Gunakan: UPVOTE_POST [POST_ID]\n" COLOR_RESET);
        return;
    }

    // Cek jumlah masukan user
    boolean a = true;
    // validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10]; 
    wordToCString(buffer[1], targetID);

    // Perbaikan Logika Validasi
    if (!findPostGlobal(targetID)) {
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan!\n" COLOR_RESET, targetID);
        return;
    }

    Vote V;
    strCopy(V.userID, currentUser->userId);
    strCopy(V.targetID, targetID);
    V.targetType = VOTE_POST;
    V.voteType = UPVOTE;

    insertVote(V, NULL);
}

void handleDownPost(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 2) {
        printf(COLOR_RED "Perintah salah. Gunakan: DOWNVOTE_POST [POST_ID]\n" COLOR_RESET);
        return;
    }

    // Cek jumlah masukan user
    boolean a = true;
    // validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10]; 
    wordToCString(buffer[1], targetID);

    if (!findPostGlobal(targetID)) {
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan!\n" COLOR_RESET, targetID);
        return;
    }

    Vote V;
    strCopy(V.userID, currentUser->userId);
    strCopy(V.targetID, targetID);
    V.targetType = VOTE_POST;
    V.voteType = DOWNVOTE;

    insertVote(V, NULL);
}

void handleUndoPost(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 2) {
        printf(COLOR_RED "Perintah salah. Gunakan: UNDO_VOTE_POST [POST_ID]\n" COLOR_RESET);
        return;
    }
    
    boolean a = true;
    // validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10];  
    wordToCString(buffer[1], targetID);

    if (!findPostGlobal(targetID)) {
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan!\n" COLOR_RESET, targetID);
        return;
    }

    VoteTargetType type = VOTE_POST;
    undoVote(type, targetID, NULL);
}

void handleSecurity(Word* buffer, int wordCount) {
    if (wordCount != 3) {
        printf(COLOR_RED "Format salah. Gunakan: SECURITY <HASH/FILE> <ON/OFF>\n" COLOR_RESET);
        return;
    }

    boolean status = false;
    if (strCompareSensitive(buffer[2].TabWord, "ON")) {
        status = true;
    } else if (strCompareSensitive(buffer[2].TabWord, "OFF")) {
        status = false;
    } else {
        printf(COLOR_RED "Status harus ON atau OFF.\n" COLOR_RESET);
        return;
    }

    if (strCompareSensitive(buffer[1].TabWord, "HASH")) {
        
        // Jika hashing belum aktif
        if (!isHashingEnabled) {
            if (status == true) {
                // User ingin menyalakan -> Lakukan Migrasi
                setHashing(true, &globalUsers); 
                printf(COLOR_GREEN "Fitur Hashing Password: ON\n" COLOR_RESET);
            } else {
                // User ingin mematikan (padahal sudah mati)
                printf(COLOR_RED "Fitur Hashing sudah dalam keadaan OFF.\n" COLOR_RESET);
            }
        } 
        // Jika hashing sudah aktif
        else {
            printf(COLOR_RED "Fitur Hashing Password menyala dan tidak dapat dimatikan\n" COLOR_RESET);
        }

    } else if (strCompareSensitive(buffer[1].TabWord, "FILE")) {
        setEncryption(status);
        printf("Fitur Enkripsi File: %s\n", isEncryptionEnabled ? "ON" : "OFF");
        
        if (isEncryptionEnabled) {
            printf(COLOR_YELLOW "Catatan: Lakukan SAVE untuk menerapkan enkripsi pada file.\n" COLOR_RESET);
        }

    } else {
        printf(COLOR_RED"Tipe keamanan tidak dikenali. Gunakan HASH atau FILE.\n"COLOR_RESET);
    }
}

void handleShowFeed(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 3) {
        printf(COLOR_RED "Perintah salah. Gunakan: SHOW_FEED [LATEST/NEWEST] [LIMIT]\n" COLOR_RESET);
        return;
    }

    if (!(strCompareSensitive(buffer[1].TabWord, "LATEST") || strCompareSensitive(buffer[1].TabWord, "NEWEST"))) {
        printf(COLOR_RED "Urutan %s tidak dikenali!\n" COLOR_RESET, buffer[1].TabWord);
        printf(COLOR_RED "Gunakan LATEST atau NEWEST sebagai urutan yang valid.\n" COLOR_RESET);
        return;
    }

    boolean isLatest = strCompareSensitive(buffer[1].TabWord, "LATEST");

    char limitStr[5];
    wordToCString(buffer[2], limitStr);
    int limit = strToInt(limitStr);
    int followingCount = USER_FOLLOWINGCOUNT(getUserByUsername(&globalUsers, loginState.currentUsername));

    if (limit <= 0) {
         printf(COLOR_RED "Limit harus lebih besar dari 0.\n" COLOR_RESET);
         return;
    }

    Heap h;
    createHeap(&h, isLatest);

    SubgrodditAddress s = globalSubgroddits;
    char* curUserId = USER_ID(getUserByUsername(&globalUsers, loginState.currentUsername));
    int currUserIdx = searchUserId(globalUsers, curUserId);

    while(s != NIL){
        ListPost p = INFO(s).posts;
        while(p != NIL){
            char* authorID = INFO(p).author_id;

            int authorIdx = searchUserId(globalUsers, authorID);

            // current user tidak boleh sama dengan author
            if(currUserIdx != authorIdx){
                if(isFollowing(currUserIdx, authorIdx)){
                    insertHeap(&h, &INFO(p));
                }
            }
            p = NEXT(p);

        }
        s = NEXT(s);
    }

    printf(COLOR_CYAN "\n══════════════════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
    printf(COLOR_CYAN "📰  Feed: %s (sorted by %s — %s first)\n" COLOR_RESET, loginState.currentUsername,
        isLatest ? "LATEST" : "NEWEST", isLatest ? "newest" : "latest");
    printf(COLOR_CYAN "══════════════════════════════════════════════════════════════════════════════════\n" COLOR_RESET);

    if(isEmptyHeap(h) && followingCount == 0){
        printf(COLOR_RED "Feed kosong. Kamu belum mengikuti siapa pun.\n" COLOR_RESET);
        printf(COLOR_CYAN "══════════════════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
        return;
    } else if(isEmptyHeap(h)){ // udah follow, tapi belum ada yang post
        printf(COLOR_RED "Feed kosong. Belum ada yang nge-post\n" COLOR_RESET);
        printf(COLOR_CYAN "══════════════════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
        return;
    } else {
        int count = 0;
        while(!isEmptyHeap(h) && count < limit){
            Post* post = extractTop(&h);

            User* author = getUserByID(&globalUsers, post->author_id);
            char* authorName = author->username;

            printf("%d. [%s] %s (%s) - oleh %s\n", count + 1, post->post_id, post->title, post->created_at, authorName);
            count++;
        }
    }

    printf(COLOR_CYAN "══════════════════════════════════════════════════════════════════════════════════\n" COLOR_RESET);

    printf(COLOR_YELLOW "\nGunakan VIEW_POST <ID> untuk melihat detail postingan.\n" COLOR_RESET); 
}

void handleTrending(Word* buffer, int wordCount) {
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (wordCount != 4) {
        printf(COLOR_RED "Perintah salah. Gunakan: TRENDING [NAMA_SUBGRODDIT] [JUMLAH_WAKTU] [HOUR/MINUTE/SECOND]\n" COLOR_RESET);
        return;
    }

    Subgroddit* s = getSubgrodditByName(&globalSubgroddits, buffer[1].TabWord);
    if (s == NULL) {
        printf(COLOR_RED "Subgroddit %s tidak ditemukan.\n" COLOR_RESET, buffer[1].TabWord);
        return;
    }

    if (!isInteger(buffer[2])) {
        printf(COLOR_RED "Masukan jumlah waktu dalam bentuk integer.\n" COLOR_RESET);
        return;
    }

    if (!(strCompare(buffer[3].TabWord, "HOUR") || strCompare(buffer[3].TabWord, "MINUTE") || strCompare(buffer[3].TabWord, "SECOND"))) {
        printf(COLOR_RED "Satuan waktu hanya dapat HOUR/MINUTE/SECOND.\n" COLOR_RESET);
        return;
    }
    
    char amount_string[16];
    wordToCString(buffer[2], amount_string);
    int time_diff = strToInt(amount_string);
    

    printTrendingWordsInSubgroddit(s, time_diff, buffer[3].TabWord);
}

static void handleSearchUser(Word *buffer, int wordCount){
    delay(1000);
    if (!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }
    if (wordCount != 2){
        printf(COLOR_RED "Perintah salah. Gunakan: SEARCH_USER <PREFIX>;\n" COLOR_RESET);
        return;
    }
    if (buffer[1].Length == 0){
        printf(COLOR_RED "Prefix tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    char prefix[256];
    wordToCString(buffer[1], prefix);
    TrieData results[4096];

    int count = searchUsersByPrefix(prefix, results, 4096);
    printf(COLOR_LIGHT_BLUE "Menampilkan hasil pencarian user dengan prefix \"%s\"...\n\n" COLOR_RESET, prefix);
    
    if (count == 0){
        printf(COLOR_RED "Tidak ada user dengan prefix %s\n" COLOR_RESET, prefix);
        return;
    }

    for (int i = 0; i < count; i++){
        printf(COLOR_CYAN "%d. %s\n" COLOR_RESET, i + 1, results[i].originalString);
        free(results[i].originalString);
        free(results[i].id);
    }
}

static void handleSearchPost(Word *buffer, int wordCount){
    delay(1000);
    if (!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }
    if (wordCount != 2){
        printf(COLOR_RED "Perintah salah. Gunakan: SEARCH_POST <PREFIX>;\n" COLOR_RESET);
        return;
    }
    if (buffer[1].Length == 0){
        printf(COLOR_RED "Prefix tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    char prefix[256];
    wordToCString(buffer[1], prefix);
    TrieData results[4096];

    int count = searchPostsByPrefix(prefix, results, 4096);
    printf(COLOR_LIGHT_BLUE "Menampilkan hasil pencarian post dengan prefix \"%s\"...\n\n", prefix);
    
    if (count == 0){
        printf(COLOR_RED "Tidak ada post dengan prefix %s\n" COLOR_RESET, prefix);
        return;
    }

    for (int i = 0; i < count; i++){
        printf(COLOR_CYAN "%d. [%s] %s\n" COLOR_RESET, i + 1, results[i].id, results[i].originalString);
        free(results[i].originalString);
        free(results[i].id);
    }
}

static void handleSearchSubgroddit(Word *buffer, int wordCount){
    delay(1000);
    if (!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }
    if (wordCount != 2){
        printf(COLOR_RED "Perintah salah. Gunakan: SEARCH_SUBGRODDIT <PREFIX>;\n" COLOR_RESET);
        return;
    }
    if (buffer[1].Length == 0){
        printf(COLOR_RED "Prefix tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    char prefix[256];
    wordToCString(buffer[1], prefix);
    TrieData results[4096];

    int count = searchSubgrodditsByPrefix(prefix, results, 4096);
    printf(COLOR_LIGHT_BLUE "Menampilkan hasil pencarian subgroddit untuk prefix \"%s\"...\n\n" COLOR_CYAN, prefix);
    
    if (count == 0){
        printf(COLOR_RED "Tidak ada post dengan prefix %s\n" COLOR_RESET, prefix);
        return;
    }

    for (int i = 0; i < count; i++){
        printf(COLOR_CYAN "%d. %s\n" COLOR_RESET, i + 1, results[i].originalString);
        free(results[i].originalString);
        free(results[i].id);
    }
}
  
void handleRecommendation(Word* buffer, int wordCount){
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk mendapatkan followinf recommendation.\n" COLOR_RESET);
        return;
    }
    if(wordCount != 1){
        printf(COLOR_RED "Perintah salah. Gunakan: FRIEND_RECOMMENDATION\n" COLOR_RESET);
        return;
    }
    char *currUsername = getCurrentUser(&loginState);
    User *currUserNode = getUserByUsername(&globalUsers, currUsername);
    if (currUserNode == NULL) return; 
    showFollowingRecommendations(currUserNode);
}

void showHelp() {
    printf(
           BG_BLUE COLOR_WHITE STYLE_BOLD"══════════════════════════════════════════════════════════"COLOR_RESET"\n"
           BG_BLUE COLOR_WHITE STYLE_BOLD"📘  GRODDIT HELP MENU                                     " COLOR_RESET "\n"
           BG_BLUE COLOR_WHITE STYLE_BOLD"══════════════════════════════════════════════════════════"
           STYLE_RESET_BOLD COLOR_RESET "\n\n");

    printf(BG_MAGENTA COLOR_WHITE STYLE_BOLD "🗂  SYSTEM & APPLICATION" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n" COLOR_RESET);
    printf(COLOR_CYAN "  • SAVE" COLOR_RESET "                    → Menyimpan state aplikasi\n");
    printf(COLOR_CYAN "  • LOAD" COLOR_RESET "                    → Memuat konfigurasi folder\n");
    printf(COLOR_CYAN "  • SECURITY HASH/FILE ON/OFF" COLOR_RESET "\n");
    printf("                            → Mengatur hashing password & enkripsi file\n");
    printf(COLOR_CYAN "  • HELP" COLOR_RESET "                    → Menampilkan menu bantuan\n");
    printf(COLOR_CYAN "  • QUIT" COLOR_RESET "                    → Keluar dari aplikasi\n\n");

    /* ======================================================
                        USER MANAGEMENT
       ====================================================== */
    printf(BG_CYAN COLOR_BLACK STYLE_BOLD "👤  USER MANAGEMENT" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n" COLOR_RESET);
    printf(COLOR_GREEN "  • REGISTER" COLOR_RESET "                → Membuat akun baru\n");
    printf(COLOR_GREEN "  • LOGIN" COLOR_RESET "                   → Masuk ke akun\n");
    printf(COLOR_GREEN "  • LOGOUT" COLOR_RESET "                  → Keluar dari akun\n");
    printf(COLOR_GREEN "  • PROFILE [USERNAME]" COLOR_RESET "      → Melihat profil pengguna\n\n");

    /* ======================================================
                        SOCIAL FEATURES
       ====================================================== */
    printf(BG_MAGENTA COLOR_WHITE STYLE_BOLD "❤️  SOCIAL FEATURES" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n" COLOR_RESET);
    printf(COLOR_CYAN "  • FOLLOW [USERNAME]" COLOR_RESET "       → Mengikuti pengguna\n");
    printf(COLOR_CYAN "  • UNFOLLOW [USERNAME]" COLOR_RESET "     → Berhenti mengikuti\n");
    printf(COLOR_CYAN "  • FOLLOWERS [USERNAME]" COLOR_RESET "    → Daftar pengikut\n");
    printf(COLOR_CYAN "  • FOLLOWING [USERNAME]" COLOR_RESET "    → Daftar pengguna yang diikuti\n");
    printf(COLOR_CYAN "  • FRIEND_RECOMMENDATION" COLOR_RESET "   → Rekomendasi akun (BFS social graph)\n\n");

    /* ======================================================
                        POST MANAGEMENT
       ====================================================== */
    printf(BG_BLUE COLOR_WHITE STYLE_BOLD "📝  POST MANAGEMENT" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n" COLOR_RESET);
    printf(COLOR_GREEN "  • POST" COLOR_RESET "                    → Membuat postingan baru\n");
    printf(COLOR_GREEN "  • VIEW_POST [POST_ID]" COLOR_RESET "     → Melihat detail post\n");
    printf(COLOR_GREEN "  • DELETE_POST [POST_ID]" COLOR_RESET "   → Menghapus post milik sendiri\n\n");

    /* ======================================================
                        COMMENT SYSTEM
       ====================================================== */
    printf(BG_CYAN COLOR_BLACK STYLE_BOLD "💬  COMMENT SYSTEM" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n" COLOR_RESET);
    printf(COLOR_MAGENTA "  • COMMENT <POST_ID> <PARENT_ID>" COLOR_RESET "\n");
    printf("                            → Menambahkan komentar / balasan\n");
    printf(COLOR_MAGENTA "  • DELETE_COMMENT <P_ID> <C_ID>" COLOR_RESET "\n");
    printf("                            → Menghapus komentar milik sendiri\n\n");

    /* ======================================================
                        VOTING SYSTEM
       ====================================================== */
    printf(BG_MAGENTA COLOR_WHITE STYLE_BOLD "👍  VOTING SYSTEM" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n" COLOR_RESET);

    printf(COLOR_CYAN "  • UPVOTE_POST [P_ID]" COLOR_RESET "      → Upvote post\n");
    printf(COLOR_CYAN "  • DOWNVOTE_POST [P_ID]" COLOR_RESET "    → Downvote post\n");
    printf(COLOR_CYAN "  • UNDO_VOTE_POST [P_ID]" COLOR_RESET "   → Membatalkan vote post\n");

    printf(COLOR_CYAN "  • UPVOTE_COMMENT <P_ID> <C_ID>" COLOR_RESET "\n");
    printf("                            → Upvote komentar\n");
    printf(COLOR_CYAN "  • DOWNVOTE_COMMENT <P_ID> <C_ID>" COLOR_RESET "\n");
    printf("                            → Downvote komentar\n");
    printf(COLOR_CYAN "  • UNDO_VOTE_COMMENT <P_ID> <C_ID>" COLOR_RESET "\n");
    printf("                            → Menghapus vote komentar\n\n");

    /* ======================================================
                        SUBGRODDIT
       ====================================================== */
    printf(BG_BLUE COLOR_WHITE STYLE_BOLD "🏘️  SUBGRODDIT MANAGEMENT" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n" COLOR_RESET);
    printf(COLOR_GREEN "  • CREATE_SUBGRODDIT [NAME]" COLOR_RESET "  → Membuat komunitas baru\n");
    printf(COLOR_GREEN "  • SHOW_SUBGRODDITS" COLOR_RESET "          → Menampilkan seluruh subgroddit\n");
    printf(COLOR_GREEN "  • VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>" COLOR_RESET "\n");
    printf("                               Mode : HOT / NEW\n");
    printf("                               Order: INCR / DECR\n\n");

    /* ======================================================
                        SEARCH (Trie)
       ====================================================== */
    printf(BG_MAGENTA COLOR_WHITE STYLE_BOLD "🔍  ADVANCED SEARCH" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n");
    printf(COLOR_CYAN "  • SEARCH_USER <PREFIX>" COLOR_RESET "      → Cari user berdasarkan prefix\n");
    printf(COLOR_CYAN "  • SEARCH_POST <PREFIX>" COLOR_RESET "      → Cari judul post berdasarkan prefix\n");
    printf(COLOR_CYAN "  • SEARCH_SUBGRODDIT <PREFIX>" COLOR_RESET "→ Cari komunitas berdasarkan prefix\n\n");

    /* ======================================================
                        DISCOVERY
       ====================================================== */
    printf(BG_CYAN COLOR_BLACK STYLE_BOLD "📰  CONTENT DISCOVERY" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n");
    printf(COLOR_MAGENTA "  • SHOW_FEED LATEST/NEWEST <LIMIT>" COLOR_RESET "\n");
    printf("                            → Feed berdasarkan akun yang di-follow\n");
    printf(COLOR_MAGENTA "  • TRENDING <SUB> <WAKTU> <UNIT>" COLOR_RESET "\n");
    printf("                            → Analisis kata trending\n\n");

    /* ======================================================
                        EASTER EGG
       ====================================================== */
    printf(BG_BLUE COLOR_WHITE STYLE_BOLD "🍎  HIDDEN FEATURE" STYLE_RESET_BOLD COLOR_RESET "\n");
    printf(COLOR_YELLOW "------------------------------------\n");
    printf(COLOR_CYAN "  • BADAPPLE" COLOR_RESET "               → (Easter Egg) Menjalankan video ASCII\n\n");

    // FOOTER
    printf(
           BG_BLUE COLOR_WHITE STYLE_BOLD"══════════════════════════════════════════════════════════" COLOR_RESET "\n"
           BG_BLUE COLOR_WHITE STYLE_BOLD"Gunakan tanda ';' setelah setiap perintah.                " COLOR_RESET "\n"
           BG_BLUE COLOR_WHITE STYLE_BOLD"Contoh: LOGIN;   VIEW_POST P001;   FOLLOW alice;          " COLOR_RESET "\n"
           BG_BLUE COLOR_WHITE STYLE_BOLD"══════════════════════════════════════════════════════════"
           COLOR_RESET "\n");
}


static CommandMapping command_map[] = {
    {"SAVE", handleSave},
    {"LOAD", handleLoad},
    {"SECURITY", handleSecurity},

    // Fitur Pengguna
    {"REGISTER", handleRegister},
    {"LOGIN", handleLogin},
    {"PROFILE", handleProfile},
    {"LOGOUT", handleLogout},
    
    // Post Voting (Implementasi di vote.c)
    {"UPVOTE_POST", handleUpPost},
    {"DOWNVOTE_POST", handleDownPost},
    {"UNDO_VOTE_POST", handleUndoPost},

    // Comment Voting (Implementasi di vote.c)
    {"UPVOTE_COMMENT", handleUpComment},
    {"DOWNVOTE_COMMENT", handleDownComment},
    {"UNDO_VOTE_COMMENT", handleUndoComment},

    // Post Management (Implementasi di post_core.c)
    {"POST", handlePost},
    {"VIEW_POST", handleViewPost},
    {"DELETE_POST", handleDeletePost},

    // Comment Management (Implementasi di comment.c)
    {"COMMENT", handleComment},
    {"DELETE_COMMENT", handleDeleteComment},

    // Social (Implementasi di social.c)
    {"FOLLOW", handleFollow},
    {"UNFOLLOW", handleUnfollow},
    {"FOLLOWERS", handleFollower},
    {"FOLLOWING", handleFollowing},
    
    // Subgroddit
    {"CREATE_SUBGRODDIT", handleCreateSubgroddit},
    {"SHOW_SUBGRODDITS", handleShowSubgroddits},
    {"VIEW_SUBGRODDIT", handleViewSubgroddit},

    // Bonus
    {"SHOW_FEED", handleShowFeed},
    {"TRENDING", handleTrending},
    {"SEARCH_USER", handleSearchUser},
    {"SEARCH_POST", handleSearchPost},
    {"SEARCH_SUBGRODDIT", handleSearchSubgroddit},
    {"FRIEND_RECOMMENDATION", handleRecommendation},
    {"BADAPPLE", playBadApple}
};


static const int num_commands = sizeof(command_map) / sizeof(CommandMapping);

boolean processCommand(Word* buffer, int wordCount) {
    if (wordCount == 0) {
        return true;
    }

    Word command = buffer[0]; 

    if (wordStrCompare(command, "QUIT")) {
        return false; 
    }

    if(wordStrCompare(command, "HELP")) {
        showHelp();
        return true;
    }


    for (int i = 0; i < num_commands; i++) {
        if (wordStrCompare(command, command_map[i].command_name)) {
            command_map[i].function(buffer, wordCount);
            return true; 
        }
    }

    char temp[100];
    wordToCString(command, temp);
    delay(1000);
    printf(COLOR_RED STYLE_BOLD "Perintah '" COLOR_YELLOW "%s" COLOR_RED "' tidak dikenal.\n" COLOR_RESET, temp);
    delay(500);
    printf("Ketik " COLOR_YELLOW "'HELP'" COLOR_RESET " untuk daftar perintah yang tersedia.\n");
    return true; 
}