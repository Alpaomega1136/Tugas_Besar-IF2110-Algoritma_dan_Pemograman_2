#include "post.h"
#include "../search/search.h"

extern LoginState loginState;
extern ListSubgroddit globalSubgroddits;
extern User* currentUser;

// Helper untuk generate ID Post baru (Pxxx)
void generateNextPostID(char* dest) {
    int maxID = 0;
    
    // Iterasi semua subgroddit dan semua post untuk mencari ID terbesar
    SubgrodditAddress s = globalSubgroddits;
    while (s != NIL) {
        PostAddress p = INFO(s).posts;
        while (p != NIL) {
            char* currentIDStr = INFO(p).post_id; // Pxxx
            int currentIDVal = extractIDNumber(currentIDStr);
            if (currentIDVal > maxID) {
                maxID = currentIDVal;
            }
            p = NEXT(p);
        }
        s = NEXT(s);
    }

    maxID++; // Increment ID terbesar

    // Format string P + 3 digit angka (P001, P010, P100)
    dest[0] = 'P';
    if (maxID < 10) {
        dest[1] = '0'; dest[2] = '0';
        intToStr(maxID, 1, dest + 3);
    } else if (maxID < 100) {
        dest[1] = '0';
        intToStr(maxID, 2, dest + 2);
    } else {
        intToStr(maxID, 3, dest + 1);
    }
    dest[4] = '\0'; // Asumsi max 999 post
}

// Helper untuk membaca input string panjang (dengan spasi) dari user
// sampai menekan Enter (newline)
void readInputString(char* dest, int maxLen) {
    STARTWORD();
    if (EndWord) {
        dest[0] = '\0';
        return;
    }
    
    int len = 0;
    // Salin kata pertama
    for (int i = 0; i < currentWord.Length; i++) {
        if (len < maxLen) dest[len++] = currentWord.TabWord[i];
    }

    // Jika ada kata selanjutnya di baris yang sama
    while (currentChar != '\n' && currentChar != ';') {
        ADVWORD();
        if (len < maxLen) dest[len++] = ' '; // Tambah spasi antar kata
        for (int i = 0; i < currentWord.Length; i++) {
            if (len < maxLen) dest[len++] = currentWord.TabWord[i];
        }
    }
    dest[len] = '\0';
}

void handlePost(Word* buffer, int word_count) {
    delay(1000);
    // 1. Cek Login
    if (!isLoggedIn(&loginState)) {
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    // 2. Input Nama Subgroddit
    printf(COLOR_BLUE "\nMasukkan nama Subgroddit:\n" COLOR_RESET COLOR_YELLOW ">> " COLOR_RESET);
    STARTWORD();
    char subName[255];
    wordToCString(currentWord, subName);

    // Validasi Subgroddit
    Subgroddit* targetSub = getSubgrodditByName(&globalSubgroddits, subName);
    if (targetSub == NULL) {
        printf(COLOR_RED "Subgroddit %s belum ditemukan!\n" COLOR_RESET, subName);
        printf(COLOR_YELLOW "Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n" COLOR_RESET);
        return;
    }

    // 3. Input Judul
    printf(COLOR_BLUE "\nMasukkan judul post:\n" COLOR_RESET COLOR_YELLOW ">> " COLOR_RESET);
    char title[255];
    readInputString(title, 254);

    // 4. Input Konten
    printf(COLOR_BLUE "\nMasukkan konten post:\n" COLOR_RESET COLOR_YELLOW ">> " COLOR_RESET);
    char content[1000];
    readInputString(content, 999);

    char badWordTitle[100];
    char badWordContent[100];
    boolean titleSafe = isContentSafe(title, badWordTitle);
    boolean contentSafe = isContentSafe(content, badWordContent);

    if(!titleSafe || !contentSafe){
        printf(COLOR_RED "\nPost gagal dibuat karena mengandung kata terlarang: \"");

        if(!titleSafe){
            printf("%s", badWordTitle);
        }

        // kalau judul ama konten ada blacklist kata, kasih koma
        if(!titleSafe && !contentSafe){
            printf(", ");
        }
        
        if(!contentSafe){
            printf("%s", badWordContent);
        }
        printf("\".\n" COLOR_RESET);
        return;
    }

    // 5. Buat Data Post Baru
    Post newPost;
    generateNextPostID(newPost.post_id); // Generate ID: P001, dst
    
    strCopy(newPost.subgroddit_id, targetSub->subgroddit_id);
    strCopy(newPost.author_id, currentUser->userId);
    strCopy(newPost.title, title);
    strCopy(newPost.content, content);
    formatCurrentTime(newPost.created_at);
    
    newPost.upvotes = 0;
    newPost.downvotes = 0;
    
    // Inisialisasi Tree Komentar Kosong
    CreateCommentTree(&(newPost.comments));

    // 6. Masukkan ke List Post di Subgroddit tersebut
    insertPost(&(targetSub->posts), newPost);

    // 7. Update Stats User (Post Count + 1)
    incrementPostCount(currentUser);

    // 8. Add post to Trie for search functionality
    insertPostToTrie(newPost.title, newPost.post_id);

    printf(COLOR_GREEN "\nPost berhasil dibuat dengan ID: %s di Subgroddit %s!\n" COLOR_RESET, newPost.post_id, subName);
}

void handleViewPost(Word* buffer, int word_count) {
    delay(1000);
    if (word_count != 2) {
        printf(COLOR_RED "Perintah salah. Gunakan: VIEW_POST [POST_ID];\n" COLOR_RESET);
        return;
    }

    char targetID[10];
    wordToCString(buffer[1], targetID);

    // Cari Post di seluruh global
    Post* p = findPostGlobal(targetID);

    if (p == NULL) {
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan.\n" COLOR_RESET, targetID);
        return;
    }

    // Ambil data author post untuk ditampilkan username-nya
    User* author = getUserByID(&globalUsers, p->author_id);
    char* authorName = (author != NULL) ? author->username : "Unknown";
    
    // Ambil nama subgroddit
    Subgroddit* s = getSubgrodditByID(&globalSubgroddits, p->subgroddit_id);
    char* subName = (s != NULL) ? s->name : "Unknown";

    // Tampilkan Header
    printf(COLOR_BLUE "\n═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
    printf(COLOR_CYAN "[%s] " COLOR_RESET COLOR_YELLOW "%s" COLOR_RESET "\n", subName, p->title);
    printf(COLOR_CYAN "oleh: %s (%s)\n" COLOR_RESET, authorName, p->created_at);
    printf(COLOR_BLUE "═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
    printf(COLOR_LIGHT_BLUE "%s\n" COLOR_RESET, p->content);
    printf("\n" COLOR_GREEN "↑ %d" COLOR_RESET "   " COLOR_RED "↓ %d" COLOR_RESET "\n", p->upvotes, abs(p->downvotes));
    printf(COLOR_BLUE "═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
    
    printf(COLOR_CYAN "Komentar:\n" COLOR_RESET);
    if (p->comments == NULL) {
        printf(COLOR_CYAN "   (Belum ada komentar)\n" COLOR_RESET);
    } else {
        int count = 0;
        printCommentTree(p->comments, 0, &count); // Panggil fungsi dari comment.c
    }
    printf(COLOR_BLUE "═══════════════════════════════════════════════════════════════════════\n" COLOR_RESET);
}

void handleDeletePost(Word* buffer, int word_count) {
    delay(1000);
    if(!loginState.isLoggedIn){
        printf(COLOR_RED "Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n" COLOR_RESET);
        return;
    }

    if (word_count != 2) {
        printf(COLOR_RED "Perintah salah. Gunakan: DELETE_POST [POST_ID];\n" COLOR_RESET);
        return;
    }

    char targetID[10];
    wordToCString(buffer[1], targetID);

    // Cari post ada di subgroddit mana
    SubgrodditAddress s = globalSubgroddits;
    PostAddress p = NIL;
    PostAddress prev = NIL;
    boolean found = false;

    // Manual traversal untuk bisa delete node (butuh pointer ke prev)
    while (s != NIL && !found) {
        p = INFO(s).posts;
        prev = NIL;
        while (p != NIL) {
            if (strCompare(INFO(p).post_id, targetID)) {
                found = true;
                break;
            }
            prev = p;
            p = NEXT(p);
        }
        if (!found) s = NEXT(s);
    }

    if (!found || p == NIL) {
        printf(COLOR_RED "Post [%s] tidak ditemukan!\n" COLOR_RESET, targetID);
        printf(COLOR_MAGENTA "Anda tidak bisa menghapus fakta bahwa dia tidak dengan mu </3!!\n" COLOR_RESET);
        return;
    }

    // Cek Ownership
    if (!strCompare(INFO(p).author_id, currentUser->userId)) {
        printf(COLOR_RED "Anda bukan pembuat post [%s]!\n" COLOR_RESET, targetID);
        printf(COLOR_YELLOW "Hanya pembuat post yang dapat menghapus postingan ini.\n" COLOR_RESET);
        return;
    }

    printf(COLOR_YELLOW "Apakah Anda yakin ingin menghapus post [%s]? (Y/N)\n" COLOR_RESET, targetID);
    printf(COLOR_YELLOW ">> " COLOR_RESET);
    STARTWORD();
    char confirm[5];
    wordToCString(currentWord, confirm);

    if (strCompareSensitive(confirm, "Y") || strCompareSensitive(confirm, "y")) {
        // Simpan title sebelum post dihapus dari memory
        char postTitle[255];
        strCopy(postTitle, INFO(p).title);
        char postID[10];
        strCopy(postID, INFO(p).post_id);

        // Hapus dari Linked List
        if (prev == NIL) {
            // Elemen pertama
            INFO(s).posts = NEXT(p);
        } else {
            NEXT(prev) = NEXT(p);
        }
        
        // Deallocate Memory Post (termasuk Comment Tree di dalamnya)
        // Pastikan DeallocateCommentNode menghapus seluruh tree
        if (INFO(p).comments != NULL) {
            DeallocateCommentNode(INFO(p).comments);
        }
        
        free(p);

        // Remove post from Trie
        removePostFromTrie(postTitle, postID);

        // Update User Stats
        decrementPostCount(currentUser);

        printf(COLOR_GREEN "\nPost [%s] dan seluruh komentar terkait berhasil dihapus.\n" COLOR_RESET, postID);
    } else {
        printf(COLOR_GREEN "Penghapusan dibatalkan.\n" COLOR_RESET);
    }
}