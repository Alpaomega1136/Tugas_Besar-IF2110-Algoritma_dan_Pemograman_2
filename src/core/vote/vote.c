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

void insertVote(Vote newVote, const char* postID) 
{
    Post* post = NULL;
    Comment* comment = NULL;
    char* authorID = NULL;
    char* type = NULL;

    // Validasi Target vs Voter
    if (newVote.targetType == VOTE_POST) {
        post = findPostGlobalVote(newVote.targetID);
        if(!post) {
            printf(COLOR_RED "Post dengan ID %s tidak ditemukan!\n" COLOR_RESET, newVote.targetID); 
            return;
        }
        authorID = post->author_id;
        type = "post";
    } else {
        if (postID != NULL) {
            post = findPostGlobalVote((char*)postID);
        }
        int commentID = strToInt(newVote.targetID);
        comment = getCommentByID(commentID);
        if(!comment) {
            printf(COLOR_RED "Komentar #%d tidak ditemukan pada post [%s]!\n" COLOR_RESET, commentID, postID); 
            return;
        }
        authorID = comment->author_id;
        type = "komentar";
    }

    // Self-Voting
    if (strCompareSensitive(authorID, currentUser->userId)) {
        char* voteType = (newVote.targetType == VOTE_POST) ? "post" : "komentar";
        printf(COLOR_RED "Anda tidak dapat memberikan vote pada %s Anda sendiri!\n" COLOR_RESET, voteType);
        return;
    }

    // Existing Vote
    VoteAddress existingNode = getVoteNode(currentUser->userId, newVote.targetType, newVote.targetID);

    if (existingNode == NULL) {
        // Vote Baru 
        insertLastVote(newVote);
        if (newVote.voteType == UPVOTE){
            applyVoteChanges(post, comment, 1, 1, 0); 
            if(newVote.targetType == VOTE_POST){
                printf(COLOR_GREEN "Anda berhasil memberikan upvote pada %s [%s].\n" COLOR_RESET, type, newVote.targetID);
            } else {
                printf(COLOR_GREEN "Anda berhasil memberikan upvote pada %s #%s di post [%s].\n" COLOR_RESET, type, newVote.targetID, postID);
            }
        } else{
            applyVoteChanges(post, comment, -1, 0, 1); 
            if(newVote.targetType == VOTE_POST){
                printf(COLOR_GREEN "Anda berhasil memberikan downvote pada %s [%s].\n" COLOR_RESET, type, newVote.targetID);   
            } else {
                printf(COLOR_GREEN "Anda berhasil memberikan downvote pada %s #%s di post [%s].\n" COLOR_RESET, type, newVote.targetID, postID);
            }
        }
    } else {
        // Update Vote Lama
        Vote* oldVote = &existingNode->info;
        if (oldVote->voteType == newVote.voteType) {
            char* voteStr = (newVote.voteType == UPVOTE) ? "upvote" : "downvote";
            if(newVote.targetType == VOTE_POST){
                printf(COLOR_RED "Anda sudah memberikan %s pada %s [%s].\n" COLOR_RESET, voteStr, type, newVote.targetID);
            } else {
                printf(COLOR_RED "Anda sudah memberikan %s pada %s #%s di post [%s].\n" COLOR_RESET, voteStr, type, newVote.targetID, postID);
            }
            return;
        }
        
        oldVote->voteType = newVote.voteType; // Ubah tipe vote
        
        if (newVote.voteType == UPVOTE){
            applyVoteChanges(post, comment, 2, 1, -1); 
            if(newVote.targetType == VOTE_POST){
                printf(COLOR_GREEN "Vote Anda pada %s [%s] berhasil diubah menjadi upvote.\n" COLOR_RESET, type, newVote.targetID);
            } else {
                printf(COLOR_GREEN "Vote Anda pada %s #%s di post [%s] berhasil diubah menjadi upvote.\n" COLOR_RESET, type, newVote.targetID, postID);
            }
        } else{
            applyVoteChanges(post, comment, -2, -1, 1); 
            if(newVote.targetType == VOTE_POST){
                printf(COLOR_GREEN "Vote Anda pada %s [%s] berhasil diubah menjadi downvote.\n" COLOR_RESET, type, newVote.targetID);
            } else {
                printf(COLOR_GREEN "Vote Anda pada %s #%s di post [%s] berhasil diubah menjadi downvote.\n" COLOR_RESET, type, newVote.targetID, postID);
            }
        }
    }
}

void undoVote(VoteTargetType targetType, const char* targetID, const char* postID){
    Vote oldVote;
    /* Hapus Vote dari List */
    char* typeStr = (targetType == VOTE_POST) ? "post" : "komentar";
    if (!deleteVote(currentUser->userId, targetType, targetID, &oldVote)) {
        if(targetType == VOTE_POST){
            printf(COLOR_RED "Anda belum memberikan vote pada post [%s].\n" COLOR_RESET, targetID);   
        } else {
            printf(COLOR_RED "Anda belum memberikan vote pada komentar #%s di post [%s].\n" COLOR_RESET, targetID, postID);
        }
        return;
    }

    /* Update Karma & Count */
    Post* post = NULL;
    Comment* comment = NULL;
    
    if (oldVote.targetType == VOTE_POST) {
        post = findPostGlobalVote((char*)oldVote.targetID);
    } else { 
        if (postID != NULL) {
            post = findPostGlobalVote((char*)postID);
        }

        comment = getCommentByID(strToInt((char*)oldVote.targetID));
    }

    if (oldVote.voteType == UPVOTE) applyVoteChanges(post, comment, -1, -1, 0);
    else applyVoteChanges(post, comment, 1, 0, -1);
    if(targetType == VOTE_POST){
        printf(COLOR_GREEN "Vote Anda pada post [%s] berhasil dibatalkan.\n" COLOR_RESET, targetID);
    } else {
        printf(COLOR_GREEN "Vote Anda pada komentar #%s di post [%s] berhasil dibatalkan.\n" COLOR_RESET, targetID, postID);
    }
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