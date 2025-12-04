#include <stdio.h>
#include <stdlib.h>
#include "../../utils/string.h"
#include "../../adt/data/voting.h"
#include "../../adt/data/user/list-user.h" 

ListVote globalVotes;
ListUser globalUsers;

int main() {
    CreateListVote(&globalVotes);
    createListUser(&globalUsers);

    printf("--- Pengujian Modul Voting ---\n");

    Vote v1 = {"U001", VOTE_POST, "P001", UPVOTE};
    Vote v2 = {"U002", VOTE_POST, "P001", DOWNVOTE};
    Vote v3 = {"U003", VOTE_COMMENT, "C002", UPVOTE};
    
    // Pengujian insertLastVote
    printf("\n1. Pengujian insertLastVote:\n");
    insertLastVote(v1);
    insertLastVote(v2);
    insertLastVote(v3);
    
    printf("3 Vote dimasukkan ke globalVotes.\n");

    // Pengujian getVoteNode
    printf("\n2. Pengujian getVoteNode (Mencari C002):\n");
    VoteAddress foundNode = getVoteNode("U003", VOTE_COMMENT, "C002");
    
    // Perbaikan pengecekan
    if (foundNode != NULL && foundNode->info.voteType == UPVOTE) { 
        printf("Vote C002 ditemukan. User: %s, Vote: UPVOTE.\n", foundNode->info.userID);
    } else {
        printf("Vote C002 gagal ditemukan atau data salah.\n");
    }

    // Pengujian applyVoteChanges 
    printf("\n3. Pengujian applyVoteChanges:\n");
    
    // Setup Dummy Post & comment
    Post targetPost;
    strCopy(targetPost.post_id, "P005");
    strCopy(targetPost.author_id, "AuthA");
    targetPost.upvotes = 10;
    targetPost.downvotes = 5;

    Comment targetComment;
    targetComment.comment_id = 99;
    strCopy(targetComment.author_id, "AuthB");
    targetComment.upvotes = 20;
    targetComment.downvotes = 10;

    printf("   Initial Post P005: 10 up, 5 down.\n");
    printf("   Initial Comment 99: 20 up, 10 down.\n");

    applyVoteChanges(&targetPost, NULL, 1, 1, 0); 
    printf("   After Upvote Post: %d up, %d down (Expected: 11, 5)\n", targetPost.upvotes, targetPost.downvotes);

    applyVoteChanges(NULL, &targetComment, -1, 0, 1);
    printf("   After Downvote Comment: %d up, %d down (Expected: 20, 11)\n", targetComment.upvotes, targetComment.downvotes);

    // Pengujian deleteVote
    printf("\n4. Pengujian deleteVote:\n");
    Vote deleted;
    
    // Hapus Vote P001
    if (deleteVote("U001", VOTE_POST, "P001", &deleted)) {
        printf("Vote P001 berhasil dihapus. User: %s.\n", deleted.userID);
    } else {
        printf("Vote P001 gagal dihapus.\n");
    }
    
    // Hapus Vote non-existent
    if (!deleteVote("U999", VOTE_COMMENT, "P999", NULL)) {
        printf("Vote P999 tidak ditemukan (sesuai ekspektasi).\n");
    } else {
        printf("Vote P999 seharusnya gagal dihapus.\n");
    }

    printf("\n--- Pengujian Selesai ---\n");
    
    // Pembersihan ListVote global
    VoteAddress current = globalVotes.first;
    while (current != NULL) {
        VoteAddress next = current->next;
        free(current);
        current = next;
    }
    globalVotes.first = NULL;
    globalVotes.last = NULL;
    
    return 0;
}

/* Cara menjalankan : gcc -o test_voting \
src/adt/testing/testing-voting.c \
src/adt/data/voting.c \
src/adt/data/post.c \
src/adt/data/commenting.c \
src/adt/data/user/list-user.c \
src/adt/data/user/user.c \
src/utils/string.c \
src/adt/mesin/mesinkata.c \
src/adt/mesin/mesinkarakter.c \
-Isrc, kemudian jalankan ./test_voting */

/* Hasil : 
--- Pengujian Modul Voting ---

1. Pengujian insertLastVote:
3 Vote dimasukkan ke globalVotes.

2. Pengujian getVoteNode (Mencari C002):
Vote C002 ditemukan. User: U003, Vote: UPVOTE.

3. Pengujian applyVoteChanges:
   Initial Post P005: 10 up, 5 down.
   Initial Comment 99: 20 up, 10 down.
   After Upvote Post: 11 up, 5 down (Expected: 11, 5)
   After Downvote Comment: 20 up, 11 down (Expected: 20, 11)

4. Pengujian deleteVote:
Vote P001 berhasil dihapus. User: U001.
Vote P999 tidak ditemukan (sesuai ekspektasi).

--- Pengujian Selesai ---
*/