#include "commandhandler.h"
#include "utils/string.h"
#include "database.h"

const char* CONFIG_BASE_PATH = "Data";

extern ListUser globalUsers;
extern GraphSocial globalSocialGraph;
extern ListSubgroddit globalSubgroddits;
extern ListVote globalVotes;
extern User* currentUser; 

static void handleTestAngka(Word* buffer, int word_count) {
    printf(COLOR_CYAN "Mulai tes angka:\n" COLOR_RESET);
    for (int i = 1; i < word_count; i++) {
        printf("  Kata ke-%d: ", i);
        if(isInteger(buffer[i])){
            printf(COLOR_GREEN "nilai integer -> %d\n" COLOR_RESET, wordToInteger(buffer[i], 0));
        } else {
            char tempStr[100];
            wordToCString(buffer[i], tempStr);
            printf(COLOR_YELLOW "string -> %s\n" COLOR_RESET, tempStr);
        }
    }
}

static void handleSave(Word* buffer, int word_count) {
    delay(1000);
    if (word_count != 1) {
        printf(COLOR_RED "Perintah salah. Gunakan: SAVE;\n" COLOR_RESET);
        return;
    }
    printf("Masukkan nama folder penyimpanan: ");
    STARTWORD();
    
    if (EndWord) {
        printf(COLOR_RED "Nama folder tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    char folderName[200];
    char fullPath[250];
    wordToCString(currentWord, folderName);
    
    conCatPath(fullPath, CONFIG_BASE_PATH, folderName);

    struct stat st = {0};
    if (stat(fullPath, &st) == -1) {
        printf("\nBelum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.", folderName, folderName);
        printf("Mohon tunggu"); slowPrint(". . .", 100);
        slowPrint("1 . . .", 500);saveAllConfig(fullPath);slowPrint("2 . . .", 500);slowPrint("3 . . .", 500);
        printf("%s sudah berhasil dibuat.\n", folderName);
    }
    printf("\nAnda akan melakukan penyimpanan di %s.\n", folderName);
    printf("Mohon tunggu"); slowPrint(". . .", 100);
    slowPrint("1 . . .", 500);saveAllConfig(fullPath);slowPrint("2 . . .", 500);slowPrint("3 . . .", 500); 
    printf("Penyimpanan telah berhasil dilakukan!\n");
    return;
}

static void handleLoad(Word* buffer, int word_count) {
    delay(1000);
    if (word_count != 1) {
        printf(COLOR_RED "Perintah salah. Gunakan: LOAD;\n" COLOR_RESET);
        return;
    }
    if (currentUser != NULL) {
        printf(COLOR_RED "Anda harus keluar terlebih dahulu untuk melakukan perintah ini.\n" COLOR_RESET);
        return;
    }
    
    printf("Masukkan nama folder yang hendak dimuat: ");
    STARTWORD(); 

    if (EndWord) {
        printf(COLOR_RED "Nama folder tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    char folderName[200];
    char fullPath[250];
    wordToCString(currentWord, folderName);
    conCatPath(fullPath, CONFIG_BASE_PATH, folderName);
    struct stat st = {0};
    if (stat(fullPath, &st) == -1) {
        printf(COLOR_RED "Tidak ada folder yang dimaksud!\n" COLOR_RESET);
        return;
    }
    printf("\nAnda akan melakukan pemutaan dari %s.\n", folderName);
    printf("Mohon tunggu"); slowPrint(". . .", 100);
    slowPrint("1 . . .", 500);loadAllConfig(fullPath);slowPrint("2 . . .", 500);slowPrint("3 . . .", 500); 
    printf("Pemuatan selesai!\n");
    return;
}

void handleCreateSubgroddit(Word* buffer, int word_count) {
    delay(1000);
    if (word_count != 2) {
        printf(COLOR_RED "Perintah salah. Gunakan: CREATE_SUBGRODDIT [NAMA];\n" COLOR_RESET);
        return;
    }
    if (currentUser != NULL) {
        printf(COLOR_RED "Anda harus keluar terlebih dahulu untuk melakukan perintah ini.\n" COLOR_RESET);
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
        printf(COLOR_RED "Subgroddit tersebut sudah ada.\n" COLOR_RESET);
        return;
    }
    
    
    addNewSubgroddit(&globalSubgroddits, buffer[1].TabWord);
    printf("Subgroddit %s berhasil dibuat!\n", buffer[1].TabWord);
    return;
}

void handleShowSubgroddits(Word* buffer, int word_count) {
    displaySubgrodditNames(&globalSubgroddits);
}

<<<<<<< HEAD
static void handleComment(Word *buffer, int word_count)
{
    delay(1000);
    if (word_count < 3)
    {
        printf(COLOR_RED "Perintah salah. Gunakan: COMMENT <post_id> <comment_id>;\n" COLOR_RESET);
        return;
    }
    if (currentUser == NULL)
    {
        printf(COLOR_RED "Anda harus login terlebih dahulu untuk melakukan perintah ini.\n" COLOR_RESET);
        return;
    }
    if (!IsInteger(buffer[2]))
    {
        printf(COLOR_RED "Comment ID tidak valid.\n" COLOR_RESET);
        return;
    }

    char post_id[10];
    WordToCString(buffer[1], post_id);
    int comment_id = WordToInteger(buffer[2], -2);

    if (!isPostID(post_id))
    {
        printf(COLOR_RED "Post ID tidak valid.\n" COLOR_RESET);
        return;
    }

    if (comment_id < -1)
    {
        printf(COLOR_RED "Comment ID tidak valid.\n" COLOR_RESET);
        return;
    }

    Post *targetPost = FindPostGlobal(post_id);
    if (targetPost == NULL)
    {
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan.\n" COLOR_RESET, post_id);
        return;
    }

    Comment *targetComment = FindCommentGlobal(comment_id);
    if (targetComment == NULL && comment_id != -1)
    {
        printf(COLOR_RED "Komentar dengan ID %d tidak ditemukan.\n" COLOR_RESET, comment_id);
        return;
    }

    printf("Masukkan isi komentar: ");
    STARTWORD();
    if (EndWord)
    {
        printf(COLOR_RED "Isi komentar tidak boleh kosong.\n" COLOR_RESET);
        return;
    }

    char commentContent[281];
    WordToCString(currentWord, commentContent);
    Comment newComment;
    newComment.comment_id = GenerateUniqueCommentID();
    strcpy(newComment.author_id, currentUser->userId); // kyknya gaboleh
    strcpy(newComment.content, commentContent);
    newComment.upvotes = 0;
    newComment.downvotes = 0;

    if (comment_id == -1)
    {
        printf("Komentar berhasil ditambahkan ke Post %s.\n", post_id);
    }
    else
    {
        printf("Balasan berhasil ditambahkan ke komentar #%d.\n", comment_id);
    }
    InsertComment(&(targetPost->comments), newComment, comment_id);
}

static void handleDeleteComment(Word *buffer, int word_count)
{
    delay(1000);
    if (word_count < 3)
    {
        printf(COLOR_RED "Perintah salah. Gunakan: DELETE_COMMENT <post_id> <comment_id>;\n" COLOR_RESET);
        return;
    }
    if (currentUser == NULL)
    {
        printf(COLOR_RED "Anda harus login terlebih dahulu untuk melakukan perintah ini.\n" COLOR_RESET);
        return;
    }
    if (!IsInteger(buffer[1]))
    {
        printf(COLOR_RED "Comment ID tidak valid.\n" COLOR_RESET);
        return;
    }

    int comment_id = WordToInteger(buffer[1], -2);

    if (comment_id < 0)
    {
        printf(COLOR_RED "Comment ID tidak valid.\n" COLOR_RESET);
        return;
    }

    char post_id[10];
    WordToCString(buffer[1], post_id);
    int comment_id = WordToInteger(buffer[2], -2);

    if (!isPostID(post_id))
    {
        printf(COLOR_RED "Post ID tidak valid.\n" COLOR_RESET);
        return;
    }

    Post *targetPost = FindPostGlobal(post_id);
    if (targetPost == NULL)
    {
        printf(COLOR_RED "Post dengan ID %s tidak ditemukan.\n" COLOR_RESET, post_id);
        return;
    }

    Comment *targetComment = FindCommentGlobal(comment_id);
    if (targetComment == NULL)
    {
        printf(COLOR_RED "Komentar dengan ID %d tidak ditemukan.\n" COLOR_RESET, comment_id);
        return;
    }

    if (strcmp(targetComment->author_id, currentUser->userId) != 0)
    {
        printf(COLOR_RED "Anda hanya dapat menghapus komentar yang Anda buat sendiri.\n" COLOR_RESET);
        return;
    }

    boolean success = RemoveComment(&(targetPost->comments), comment_id);

    if (success)
    {
        printf("Komentar #%d dan semua reply di bawahnya berhasil dihapus dari post %s.\n", comment_id, post_id);
    }
    else
    {
        // Harusnya gak terjadi karena sudah dicek sebelumnya
        printf(COLOR_RED "Gagal menghapus komentar.\n" COLOR_RESET, comment_id, post_id);
    }
}

=======
>>>>>>> e6b4b859d223c9d0c1106a63b0c0e38fcc6e477c
static CommandMapping command_map[] = {
    {"TEST_ANGKA", handleTestAngka},
    {"SAVE", handleSave},
    {"LOAD", handleLoad},
    {"COMMENT", handleComment},
    {"DELETE_COMMENT", handleDeleteComment},
    {"CREATE_SUBGRODDIT", handleCreateSubgroddit},
    {"SHOW_SUBGRODDITS", handleShowSubgroddits},
    {"FOLLOW", handleFollow},
    {"UNFOLLOW", handleUnfollow},
    {"FOLLOWERS", handleFollower},
    {"FOLLOWING", handleFollowing}
};

static const int num_commands = sizeof(command_map) / sizeof(CommandMapping);

boolean processCommand(Word* buffer, int word_count) {
    if (word_count == 0) {
        return true;
    }

    Word command = buffer[0]; 

    if (wordStrCompare(command, "QUIT")) {
        return false; 
    }

    if(wordStrCompare(command, "HELP")) {
        printf(COLOR_YELLOW STYLE_BOLD "Perintah yang tersedia:\n" COLOR_RESET);
        for (int i = 0; i < num_commands; i++) {
            printf("  - " COLOR_YELLOW "%s\n" COLOR_RESET, command_map[i].command_name);
        }
        printf("  - " COLOR_YELLOW "HELP\n" COLOR_RESET);
        printf("  - " COLOR_YELLOW "QUIT\n" COLOR_RESET);
        
        return true;
    }


    for (int i = 0; i < num_commands; i++) {
        if (wordStrCompare(command, command_map[i].command_name)) {
            command_map[i].function(buffer, word_count);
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