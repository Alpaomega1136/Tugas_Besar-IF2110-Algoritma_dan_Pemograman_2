#include "comment.h"
#include "core/database.h"
#include "core/pengguna/pengguna.h"
#include "utils/string.h"
#include <stdio.h>

/* Variabel Global Eksternal */
extern ListSubgroddit globalSubgroddits;
extern User* currentUser;
extern LoginState loginState;
extern ListUser globalUsers; // Ditambahkan untuk printCommentTree

/* ==========================================================
   BAGIAN 1: HELPER & ID GENERATOR (Versi Aman)
   ========================================================== */

// Helper internal untuk validasi login
static boolean validate_login() {
    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda harus login terlebih dahulu.\n" COLOR_RESET);
        return false;
    }
    return true;
}

// Helper rekursif untuk mencari ID terbesar (Agar aman saat Load)
int getGlobalMaxCommentIDHelper(CommentTree node) {
    if (node == NULL) return 0;
    int max = node->data.comment_id;
    
    int maxChild = getGlobalMaxCommentIDHelper(node->firstChild);
    if (maxChild > max) max = maxChild;
    
    int maxSibling = getGlobalMaxCommentIDHelper(node->nextSibling);
    if (maxSibling > max) max = maxSibling;
    
    return max;
}

// Generator ID Unik (Scanning seluruh data)
int GenerateUniqueCommentID() {
    int maxID = 0;
    SubgrodditAddress s = globalSubgroddits;
    while (s != NIL) {
        PostAddress p = INFO(s).posts;
        while (p != NIL) {
            int localMax = getGlobalMaxCommentIDHelper(INFO(p).comments);
            if (localMax > maxID) maxID = localMax;
            p = NEXT(p);
        }
        s = NEXT(s);
    }
    return maxID + 1;
}

// Helper untuk membaca input kalimat panjang (dengan spasi)
static void readInputString(char* dest, int maxLen) {
    STARTWORD();
    if (EndWord) {
        dest[0] = '\0';
        return;
    }
    int len = 0;
    for (int i = 0; i < currentWord.Length; i++) {
        if (len < maxLen) dest[len++] = currentWord.TabWord[i];
    }
    while (currentChar != '\n' && currentChar != ';') {
        ADVWORD();
        if (len < maxLen) dest[len++] = ' ';
        for (int i = 0; i < currentWord.Length; i++) {
            if (len < maxLen) dest[len++] = currentWord.TabWord[i];
        }
    }
    dest[len] = '\0';
}

/* ==========================================================
   BAGIAN 2: FUNGSI DATA (Sesuai Kode Teman)
   ========================================================== */

Comment* getCommentByID(int id) {
    SubgrodditAddress pSub = globalSubgroddits;
    while (pSub != NIL) {
        ListPost pPostList = INFO(pSub).posts;
        PostAddress pPost = pPostList;
        while (pPost != NIL) {
            Address foundNode = TreeSearchNode(INFO(pPost).comments, id);
            if (foundNode != NULL) {
                return &(foundNode->data);
            }
            pPost = NEXT(pPost);
        }
        pSub = NEXT(pSub);
    }
    return NULL;
}

boolean findCommentByID(int id) {
    return (getCommentByID(id) != NULL);
}

/* ==========================================================
   BAGIAN 3: HANDLER PERINTAH (Logic Teman + Perbaikan)
   ========================================================== */

void handleComment(Word *buffer, int word_count) {
    // 1. Validasi Login
    delay(1000);
    if (!validate_login()) return;

    // 2. Validasi Format
    if (word_count < 3) {
        printf(COLOR_RED "Format salah. Gunakan: COMMENT <post_id> <comment_id>;\n" COLOR_RESET);
        return;
    }

    char post_id_str[10];
    wordToCString(buffer[1], post_id_str);

    // 3. Validasi Post ID
    Post *targetPost = findPostGlobal(post_id_str);
    if (targetPost == NULL) {
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan.\n" COLOR_RESET, post_id_str);
        return;
    }

    // 4. Validasi Comment ID (Parent)
    int parent_comment_id = -1;
    
    // Cek apakah input berupa angka (untuk ID) atau -1
    if (isInteger(buffer[2])) {
        parent_comment_id = wordToInteger(buffer[2], 0);
    } else {
        // Cek manual jika user mengetik "-1" karena isInteger kadang tidak handle minus tergantung implementasi
        char tempID[10];
        wordToCString(buffer[2], tempID);
        parent_comment_id = strToInt(tempID); // Gunakan strToInt yg sudah kita perbaiki
    }

    if (parent_comment_id != -1) {
        Address parentNode = TreeSearchNode(targetPost->comments, parent_comment_id);
        if (parentNode == NULL) {
            printf(COLOR_RED "Parent komentar ID %d tidak ditemukan di post ini.\n" COLOR_RESET, parent_comment_id);
            return;
        }
    }

    // 5. Input Konten (MENGGUNAKAN readInputString AGAR BISA SPASI)
    printf(COLOR_YELLOW "Masukkan isi komentar: " COLOR_RESET);
    // Kita bersihkan buffer sisa newline/spasi jika ada sebelum mulai baca
    // (Terkadang diperlukan tergantung implementasi mesin kata sebelumnya)
    
    char content[280];
    readInputString(content, 279);

    if (strLen(content) == 0) {
        printf(COLOR_RED "Komentar tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    char badComment[100];
    if(!isContentSafe(content, badComment)){
        printf(COLOR_RED "Komentar ditolak karena mengandung kata terlarang: \"%s\".\n" COLOR_RESET, badComment);
        return;
    }

    // 6. Simpan Komentar
    Comment newComment;
    newComment.comment_id = GenerateUniqueCommentID();
    strCopy(newComment.author_id, currentUser->userId);
    strCopy(newComment.content, content);
    newComment.upvotes = 0;
    newComment.downvotes = 0;

    TreeInsertComment(&(targetPost->comments), newComment, parent_comment_id);

    // Update stats user
    incrementCommentCount(currentUser);

    if (parent_comment_id == -1)
        printf(COLOR_GREEN "Komentar berhasil ditambahkan ke post %s (ID: %d).\n" COLOR_RESET, post_id_str, newComment.comment_id);
    else
        printf(COLOR_GREEN "Balasan berhasil ditambahkan ke komentar #%d (ID Baru: %d).\n" COLOR_RESET, parent_comment_id, newComment.comment_id);
}

void handleDeleteComment(Word *buffer, int word_count) {
    // 1. Validasi Login
    delay(1000);
    if (!validate_login()) return;

    if (word_count < 3) {
        printf(COLOR_RED "Format salah. Gunakan: DELETE_COMMENT <post_id> <comment_id>;\n" COLOR_RESET);
        return;
    }

    char post_id_str[10];
    wordToCString(buffer[1], post_id_str);
    
    int target_id = 0;
    if (isInteger(buffer[2])) {
        target_id = wordToInteger(buffer[2], 0);
    } else {
        char tempID[10];
        wordToCString(buffer[2], tempID);
        target_id = strToInt(tempID);
    }

    // 2. Cari Post
    Post *targetPost = findPostGlobal(post_id_str);
    if (targetPost == NULL) {
        printf(COLOR_RED "Post tidak ditemukan.\n" COLOR_RESET);
        return;
    }

    // 3. Cari Node Komentar
    Address targetNode = TreeSearchNode(targetPost->comments, target_id);
    if (targetNode == NULL) {
        printf(COLOR_RED "Komentar tidak ditemukan di post ini.\n" COLOR_RESET);
        return;
    }

    // 4. Cek Kepemilikan
    if (!strCompare(targetNode->data.author_id, currentUser->userId)) {
        printf(COLOR_RED "Anda hanya bisa menghapus komentar milik sendiri.\n" COLOR_RESET);
        return;
    }

    // 5. Hapus
    if (TreeRemoveComment(&(targetPost->comments), target_id)) {
        printf(COLOR_GREEN "Komentar #%d dan semua reply di bawahnya berhasil dihapus.\n" COLOR_RESET, target_id);
        decrementCommentCount(currentUser);
    } else {
        printf(COLOR_RED "Gagal menghapus komentar.\n" COLOR_RESET);
    }
}

// Helper untuk VIEW_POST (Tetap diperlukan untuk tampilan)
void printCommentTree(CommentTree node, int indent_level, int* counter) {
    if (node == NULL) return;

    User* author = getUserByID(&globalUsers, node->data.author_id);
    char* authorName = (author != NULL) ? author->username : "Unknown";

    for (int i = 0; i < indent_level; i++) printf("   ");
    if (indent_level > 0) printf("└── ");

    printf(COLOR_YELLOW "[%d] (%s) %s\n" COLOR_RESET, node->data.comment_id, authorName, node->data.content);
    
    for (int i = 0; i < indent_level; i++) printf("   ");
    if (indent_level > 0) printf("    ");
    printf(COLOR_YELLOW "\x1b[32m↑ %d\x1b[0m  \x1b[31m↓ %d\x1b[0m\n" COLOR_RESET, node->data.upvotes, abs(node->data.downvotes));

    (*counter)++;
    printCommentTree(node->firstChild, indent_level + 1, counter);
    printCommentTree(node->nextSibling, indent_level, counter);
}