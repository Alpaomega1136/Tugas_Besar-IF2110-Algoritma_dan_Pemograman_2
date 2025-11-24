#include "vote.h"

void validasiAwal(int wordCount, boolean* a);

// Helper lokal untuk mencari post global
static Post* findPostGlobalVote(char* post_id) {
    SubgrodditAddress s = globalSubgroddits;
    while (s != NIL) {
        Post* p = getPostByID(&(INFO(s).posts), post_id);
        if (p != NULL) return p;
        s = NEXT(s);
    }
    return NULL;
}

void insertVote(Vote newVote) 
{
    Post* post = NULL;
    Comment* comment = NULL;
    char* authorID = NULL;
    char* type = NULL;

    // Validasi Target vs Voter
    if (newVote.targetType == VOTE_POST) {
        post = findPostGlobalVote(newVote.targetID);
        if(!post) {
            printf("Post tidak ditemukan.\n"); 
            return;
        }
        authorID = post->author_id;
        type = "Post";
    } else {
        int commentID = strToInt(newVote.targetID);
        comment = getCommentByID(commentID);
        if(!comment) {
            printf("Komentar tidak ditemukan.\n"); 
            return;
        }
        authorID = comment->author_id;
        type = "Comment";
    }

    // Self-Voting
    if (strCompareSensitive(authorID, getUserByUsername(&globalUsers, loginState.currentUsername)->userId) == 0) {
        printf("Tidak bisa vote konten sendiri.\n");
        return;
    }

    // Existing Vote
    VoteAddress existingNode = getVoteNode(currentUser->userId, newVote.targetType, newVote.targetID);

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
    if (!deleteVote(currentUser->userId, targetType, targetID, &oldVote)) {
        printf("Belum ada vote untuk dibatalkan.\n");
        return;
    }

    /* Update Karma & Count */
    Post* post = NULL;
    Comment* comment = NULL;
    
    if (oldVote.targetType == VOTE_POST) {
        post = findPostGlobalVote((char*)oldVote.targetID);
    } else { 
        comment = getCommentByID(strToInt((char*)oldVote.targetID));
    }

    if (oldVote.voteType == UPVOTE) applyVoteChanges(post, comment, -1, -1, 0);
    else applyVoteChanges(post, comment, 1, 0, -1);
    printf("Berhasil batalkan VOTE [%s]\n\n", targetID);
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