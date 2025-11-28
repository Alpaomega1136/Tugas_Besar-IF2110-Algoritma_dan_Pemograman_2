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
            printf(COLOR_RED "Post tidak ditemukan.\n" COLOR_RESET); 
            return;
        }
        authorID = post->author_id;
        type = "Post";
    } else {
        int commentID = strToInt(newVote.targetID);
        comment = getCommentByID(commentID);
        if(!comment) {
            printf(COLOR_RED "Komentar tidak ditemukan.\n" COLOR_RESET); 
            return;
        }
        authorID = comment->author_id;
        type = "Comment";
    }

    // Self-Voting
    if (strCompareSensitive(authorID, currentUser->userId)) {
        printf(COLOR_RED "Anda tidak dapat memberikan vote pada post Anda sendiri!\n" COLOR_RED);
        return;
    }

    // Existing Vote
    VoteAddress existingNode = getVoteNode(currentUser->userId, newVote.targetType, newVote.targetID);

    if (existingNode == NULL) {
        // Vote Baru 
        insertLastVote(newVote);
        if (newVote.voteType == UPVOTE){
            applyVoteChanges(post, comment, 1, 1, 0); 
            printf(COLOR_GREEN "Anda berhasil memberikan upvote pada %s [%s]\n" COLOR_RESET, type, newVote.targetID);}
        else{
            applyVoteChanges(post, comment, -1, 0, 1); 
            printf(COLOR_GREEN "Anda berhasil memberikan downvote pada %s [%s]\n\n" COLOR_RESET, type, newVote.targetID);}
    } else {
        // Update Vote Lama
        Vote* oldVote = &existingNode->info;
        if (oldVote->voteType == newVote.voteType) {
            return;
        }
        
        oldVote->voteType = newVote.voteType; // Ubah tipe vote
        
        if (newVote.voteType == UPVOTE){
            applyVoteChanges(post, comment, 2, 1, -1); 
            printf("Vote Anda pada %s [%s] berhasil diubah menjadi upvote.\n", type, newVote.targetID);}
        else{
            applyVoteChanges(post, comment, -2, -1, 1); 
            printf("Vote Anda pada %s [%s] berhasil diubah menjadi upvote.\n", type, newVote.targetID);}
    }
}

void undoVote(VoteTargetType targetType, const char* targetID) 
{
    Vote oldVote;
    /* Hapus Vote dari List */
    char* typeStr = (targetType == VOTE_POST) ? "post" : "comment";
    if (!deleteVote(currentUser->userId, targetType, targetID, &oldVote)) {
        printf(COLOR_RED "Anda belum memberikan vote pada %s [%s]\n" COLOR_RESET, typeStr, targetID);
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
    printf(COLOR_GREEN "Vote Anda pada post [%s] berhasil dibatalkan.\n" COLOR_RESET, targetID);
}

void validasiAwal(int wordCount, boolean* a){
    // Cek jumlah masukan user
    if(wordCount < 2){
        printf(COLOR_YELLOW "Masukkan ID comment yang ingin di-vote\n" COLOR_RESET); 
        *a = false;
        return;
    }

    // Cek apakah ada user yang login (Safety Check)
    if (currentUser == NULL) {
        printf(COLOR_RED "Anda belum login! Silakan login terlebih dahulu.\n" COLOR_RESET);
        *a = false;
        return;
    }
}