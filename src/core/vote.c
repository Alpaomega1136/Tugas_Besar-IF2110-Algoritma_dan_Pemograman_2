#include "vote.h"

void insertVote(ListVote* globalVotes, ListUser* listUser, ListPost* listPost, ListUser* listComment, Vote newVote, const char* currentUserID) 
{
    Post* post = NULL;
    Comment* comment = NULL;
    char* authorID = NULL;

    // Validasi Target vs Voter
    if (newVote.target_type == VOTE_POST) {
        post = findPostByID(listPost, newVote.target_id);
        if(!post) printf("Post tidak ditemukan.\n"); return;
        authorID = post->author_id;
    } else {
        comment = findCommentByID(listComment, newVote.target_id);
        if(!comment) printf("Komentar tidak ditemukan.\n"); return;
        authorID = comment->author_id;
    }

    // Self-Voting
    if (strCompareSensitive(authorID, currentUserID) == 0) {
        printf("Tidak bisa vote konten sendiri.\n");
        return;
    }

    // Existing Vote
    Address existingNode = findVoteNode(globalVotes, currentUserID, newVote.target_type, newVote.target_id);

    if (existingNode == NULL) {
        // Vote Baru 
        insertFirstVote(globalVotes, newVote);
        if (newVote.vote_type == UPVOTE) applyVoteChanges(listUser, post, comment, 1, 1, 0);
        else applyVoteChanges(listUser, post, comment, -1, 0, 1);
    } else {
        // Update Vote Lama
        Vote* oldVote = &existingNode->info;
        if (oldVote->vote_type == newVote.vote_type) {
            printf("Anda sudah melakukan vote ini.\n");
            return;
        }
        
        oldVote->vote_type = newVote.vote_type; // Ubah tipe vote
        
        if (newVote.vote_type == UPVOTE) applyVoteChanges(listUser, post, comment, 2, 1, -1);
        else applyVoteChanges(listUser, post, comment, -2, -1, 1);
    }
}

void undoVote(ListVote* globalVotes, ListUser* listUser, ListPost* listPost, ListUser* listComment, VoteTargetType targetType, const char* targetID, const char* currentUserID) 
{
    Vote oldVote;
    /* Hapus Vote dari List */
    if (!deleteVote(globalVotes, currentUserID, targetType, targetID, &oldVote)) {
        printf("Belum ada vote untuk dibatalkan.\n");
        return;
    }

    /* Update Karma & Count */
    Post* post = NULL;
    Comment* comment = NULL;
    
    if (oldVote.target_type == VOTE_POST) post = findPostByID(listPost, oldVote.target_id);
    else comment = findCommentByID(listComment, oldVote.target_id);

    if (oldVote.vote_type == UPVOTE) applyVoteChanges(listUser, post, comment, -1, -1, 0);
    else applyVoteChanges(listUser, post, comment, 1, 0, -1);

    printf("Vote dibatalkan.\n");
}