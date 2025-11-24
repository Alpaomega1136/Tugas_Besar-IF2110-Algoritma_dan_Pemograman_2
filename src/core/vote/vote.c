#include "vote.h"

void insertVote(Vote newVote) 
{
    Post* post = NULL;
    Comment* comment = NULL;
    char* authorID = NULL;
    char* type = NULL;

    // Validasi Target vs Voter
    if (newVote.targetType == VOTE_POST) {
        post = getPostByID(newVote.targetID);
        if(!post) printf("Post tidak ditemukan.\n"); return;
        authorID = post->author_id;
        type = "Post";
    } else {
        comment = getCommentByID(&globalComments, newVote.targetID);
        if(!comment) printf("Komentar tidak ditemukan.\n"); return;
        authorID = comment->author_id;
        type = "Comment";
    }

    // Self-Voting
    if (strCompareSensitive(authorID, currentUser->userId) == 0) {
        printf("Tidak bisa vote konten sendiri.\n");
        return;
    }

    // Existing Vote
    VoteAddress existingNode = getVoteNode(currentUser, newVote.targetType, newVote.targetID);

    if (existingNode == NULL) {
        // Vote Baru 
        insertLastVote(newVote);
        if (newVote.voteType == UPVOTE){
            applyVoteChanges(post, comment, 1, 1, 0); 
            printf("Berhasil UPVOTE pada %s [%s]\n\n", type, newVote.targetID);}
        else{
            applyVoteChanges(post, comment, -1, 0, 1); 
            printf("Berhasil DOWNVOTE pada %s [%s]\n\n", type, newVote.targetID);}
    } else {
        // Update Vote Lama
        Vote* oldVote = &existingNode->info;
        if (oldVote->voteType == newVote.voteType) {
            return;
        }
        
        oldVote->voteType = newVote.voteType; // Ubah tipe vote
        
        if (newVote.voteType == UPVOTE){
            applyVoteChanges(post, comment, 2, 1, -1); 
            printf("Vote berhasil diubah menjadi UPVOTE pada %s [%s]\n\n", type, newVote.targetID);}
        else{
            applyVoteChanges(post, comment, -2, -1, 1); 
            printf("Vote berhasil diubah menjadi DOWNVOTE pada %s [%s]\n\n", type, newVote.targetID);}
    }
}

void undoVote(VoteTargetType targetType, const char* targetID) 
{
    Vote oldVote;
    /* Hapus Vote dari List */
    if (!deleteVote(currentUser, targetType, targetID, &oldVote)) {
        printf("Belum ada vote untuk dibatalkan.\n");
        return;
    }

    /* Update Karma & Count */
    Post* post = NULL;
    Comment* comment = NULL;
    
    if (oldVote.targetType == VOTE_POST) {
        post = getPostByID(oldVote.targetID);
    } else { 
        comment = getCommentByID(&globalComments, oldVote.targetID);
    }

    if (oldVote.voteType == UPVOTE) applyVoteChanges(post, comment, -1, -1, 0);
    else applyVoteChanges(post, comment, 1, 0, -1);
    printf("Berhasil batalkan VOTE [%s]\n\n", targetID);
}

void handleUpComment(Word* buffer, int wordCount){
    // Cek jumlah masukan user
    boolean a = true;
    validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10]; 
    wordToCString(buffer[1], targetID);
    int ID = strToInt(targetID);

    // Validasi ID
    if (!findCommentByID(ID)) {
        printf("Comment dengan ID '%d' tidak ditemukan.\n", ID);
        return;
    }

    Vote V;
    strCopy(V.userID, currentUser->userId);
    strCopy(V.targetID, targetID);
    V.targetType = VOTE_COMMENT;
    V.voteType = UPVOTE;

    insertVote(V);
}

void handleDownComment(Word* buffer, int wordCount){
    boolean a = true;
    validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10]; 
    wordToCString(buffer[1], targetID);
    int ID = strToInt(targetID);

    // Validasi ID
    if (!findCommentByID(ID)) {
        printf("Comment dengan ID '%d' tidak ditemukan.\n", ID);
        return;
    }

    Vote V;
    strCopy(V.userID, currentUser->userId);
    strCopy(V.targetID, targetID);
    V.targetType = VOTE_COMMENT;
    V.voteType = DOWNVOTE;

    insertVote(V);
}

void handleUndoComment(Word* buffer, int wordCount){
    boolean a = true;
    validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10]; 
    wordToCString(buffer[1], targetID);
    VoteTargetType type = VOTE_COMMENT;
    undoVote(type, targetID);
}

void handleUpPost(Word* buffer, int wordCount){
    // Cek jumlah masukan user
    boolean a = true;
    validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10]; 
    wordToCString(buffer[1], targetID);

    // Validasi ID
    if (!findPostByID(targetID)) {
        printf("Post dengan ID '%s' tidak ditemukan.\n", targetID);
        return;
    }

    Vote V;
    strCopy(V.userID, currentUser->userId);
    strCopy(V.targetID, targetID);
    V.targetType = VOTE_POST;
    V.voteType = UPVOTE;

    insertVote(V);
}

void handleDownPost(Word* buffer, int wordCount){
    // Cek jumlah masukan user
    boolean a = true;
    validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10]; 
    wordToCString(buffer[1], targetID);

    // Validasi ID
    if (!findPostByID(targetID)) {
        printf("Post dengan ID '%s' tidak ditemukan.\n", targetID);
        return;
    }

    Vote V;
    strCopy(V.userID, currentUser->userId);
    strCopy(V.targetID, targetID);
    V.targetType = VOTE_POST;
    V.voteType = DOWNVOTE;

    insertVote(V);
}

void handleUndoPost(Word* buffer, int wordCount){
    boolean a = true;
    validasiAwal(wordCount, &a);
    if (!a) return;

    char targetID[10]; 
    wordToCString(buffer[1], targetID);
    VoteTargetType type = VOTE_POST;
    undoVote(type, targetID);
}

void validasiAwal(int wordCount, boolean* a){
    // Cek jumlah masukan user
    if(wordCount < 2){
        printf("Masukkan ID comment yang ingin di-vote\n"); 
        *a = false;
        return;
    }

    // Cek apakah ada user yang login (Safety Check)
    if (currentUser == NULL) {
        printf("Anda belum login! Silakan login terlebih dahulu.\n");
        *a = false;
        return;
    }
}