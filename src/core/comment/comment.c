#include "comment.h"
#include "../database.h"
#include <stdio.h>

extern ListSubgroddit globalSubgroddits;
extern User* currentUser;

static boolean validate_login()
{
    if (currentUser == NULL)
    {
        printf("Anda harus login terlebih dahulu.\n");
        return false;
    }
    return true;
}

int GenerateUniqueCommentID()
{
    static int currentMaxID = 0;
    currentMaxID++;
    return currentMaxID;
}

Comment *getCommentByID(int id)
{
    SubgrodditAddress pSub = globalSubgroddits;

    while (pSub != NIL)
    {
        ListPost pPostList = INFO(pSub).posts;
        PostAddress pPost = pPostList;

        // 2. Iterasi Linked List Post
        while (pPost != NIL)
        {
            Address foundNode = TreeSearchNode(INFO(pPost).comments, id);

            if (foundNode != NULL)
            {
                return &(foundNode->data);
            }
            pPost = NEXT(pPost);
        }
        pSub = NEXT(pSub);
    }
    return NULL;
}

boolean findCommentByID(int id)
{
    return (getCommentByID(id) != NULL);
}

void handle_comment(Word *buffer, int word_count)
{
    if (!validate_login())
        return;

    if (word_count < 3)
    {
        printf("Format salah. Gunakan: COMMENT <post_id> <comment_id>;\n");
        return;
    }
    char post_id_str[10];
    WordToCString(buffer[1], post_id_str);

    if (!IsInteger(buffer[2]))
    {
        printf("Comment ID harus angka.\n");
        return;
    }
    int parent_comment_id = WordToInteger(buffer[2], -2);

    Post *targetPost = getPostByID(post_id_str);

    if (targetPost == NULL)
    {
        printf("Post dengan ID %s tidak ditemukan.\n", post_id_str);
        return;
    }

    if (parent_comment_id != -1)
    {
        Address parentNode = TreeSearchNode(targetPost->comments, parent_comment_id);
        if (parentNode == NULL)
        {
            printf("Parent komentar ID %d tidak ditemukan di post ini.\n", parent_comment_id);
            return;
        }
    }

    printf("Masukkan isi komentar: ");
    STARTWORD();
    if (currentWord.Length == 0)
    {
        printf("Komentar tidak boleh kosong.\n");
        return;
    }

    char content[280];
    WordToCString(currentWord, content);

    Comment newComment;
    newComment.comment_id = GenerateUniqueCommentID();

    strCopy(newComment.author_id, currentUser->userId);
    strCopy(newComment.content, content);
    newComment.upvotes = 0;
    newComment.downvotes = 0;

    TreeInsertComment(&(targetPost->comments), newComment, parent_comment_id);

    if (parent_comment_id == -1)
        printf("Komentar berhasil ditambahkan ke Post %s.\n", post_id_str);
    else
        printf("Balasan berhasil ditambahkan ke komentar #%d.\n", parent_comment_id);
}

void handle_delete_comment(Word *buffer, int word_count)
{
    if (!validate_login())
        return;

    if (word_count < 3)
    {
        printf("Format salah. Gunakan: DELETE_COMMENT <post_id> <comment_id>;\n");
        return;
    }

    char post_id_str[10];
    WordToCString(buffer[1], post_id_str);

    if (!IsInteger(buffer[2]))
    {
        printf("Comment ID harus angka.\n");
        return;
    }
    int target_id = WordToInteger(buffer[2], -2);

    Post *targetPost = getPostByID(post_id_str);
    if (targetPost == NULL)
    {
        printf("Post tidak ditemukan.\n");
        return;
    }

    Address targetNode = TreeSearchNode(targetPost->comments, target_id);

    if (targetNode == NULL)
    {
        printf("Komentar tidak ditemukan di post ini.\n");
        return;
    }

    if (strCompare(targetNode->data.author_id, currentUser->userId) != 0)
    {
        printf("Anda hanya bisa menghapus komentar milik sendiri.\n");
        return;
    }

    if (TreeRemoveComment(&(targetPost->comments), target_id))
    {
        printf("Komentar #%d berhasil dihapus.\n", target_id);
    }
    else
    {
        printf("Gagal menghapus komentar.\n");
    }
}