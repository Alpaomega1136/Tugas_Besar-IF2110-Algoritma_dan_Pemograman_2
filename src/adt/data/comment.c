#include "comment.h"
#include "subgroddit.h"
#include "post.h"

/*
 * Mengalokasikan node baru untuk pohon komentar
 */
Address AlokasiCommentNode(Comment data) {
    Address p = (Address) malloc(sizeof(NodeTree));
    if (p != NULL) {
        p->data = data;
        p->firstChild = NULL;
        p->nextSibling = NULL;
    }
    return p;
}

/*
 * Menginisialisasi pohon komentar (meng-set root jadi NULL)
 */
void CreateCommentTree(CommentTree* root) {
    *root = NULL;
}

/*
 * Mencari node komentar berdasarkan comment_id (Pre-order Traversal)
 */
Address FindCommentByID(CommentTree root, int id) {
    if (root == NULL) {
        return NULL; // Basis 1: Pohon/sub-pohon kosong
    }
    
    if (root->data.comment_id == id) {
        return root; // Basis 2: Ditemukan di node ini
    }

    // Rekursif: Cari di semua anak (firstChild)
    Address foundNode = FindCommentByID(root->firstChild, id);
    if (foundNode != NULL) {
        return foundNode;
    }

    // Rekursif: Cari di semua saudara (nextSibling)
    return FindCommentByID(root->nextSibling, id);
}

/*
 * Memasukkan komentar baru ke pohon.
 * Ini adalah fungsi inti untuk LOAD comment.csv
 */
void InsertComment(CommentTree* root, Comment data, int parent_id) {
    Address newNode = AlokasiCommentNode(data);
    if (newNode == NULL) {
        printf("Error: Alokasi memori gagal untuk komentar baru.\n");
        return;
    }

    if (parent_id == -1) {
        // --- KASUS 1: Ini adalah komentar root-level (balasan ke post) ---
        if (*root == NULL) {
            // Ini adalah komentar pertama di post ini
            *root = newNode;
        } else {
            // Cari saudara terakhir di root level
            Address temp = *root;
            while (temp->nextSibling != NULL) {
                temp = temp->nextSibling;
            }
            temp->nextSibling = newNode;
        }
    } else {
        // --- KASUS 2: Ini adalah balasan ke komentar lain ---
        // 1. Cari node parent-nya
        Address parentNode = FindCommentByID(*root, parent_id);
        
        if (parentNode == NULL) {
            // Harusnya tidak terjadi jika .csv urut, tapi ini *safety check*
            printf("Error: Parent comment dengan ID %d tidak ditemukan. Komentar %d tidak bisa ditambahkan.\n", parent_id, data.comment_id);
            free(newNode);
            return;
        }

        // 2. Masukkan sebagai anak dari parentNode
        if (parentNode->firstChild == NULL) {
            // Ini adalah balasan pertama ke komentar parent
            parentNode->firstChild = newNode;
        } else {
            // Cari saudara terakhir di level balasan ini
            Address temp = parentNode->firstChild;
            while (temp->nextSibling != NULL) {
                temp = temp->nextSibling;
            }
            temp->nextSibling = newNode;
        }
    }
}

Comment *FindCommentGlobal(int id)
{
    extern ListSubgroddit allSubgroddits;
    for (int i = 0; i < allSubgroddits.length; i++)
    {
        ListPost *postList = &(allSubgroddits.buffer[i].posts);
        for (int j = 0; j < postList->length; j++)
        {
            CommentTree commentTree = postList->buffer[j].comments;
            Address foundNode = FindCommentByID(commentTree, id);
            if (foundNode != NULL)
            {
                return &(foundNode->data);
            }
        }
    }
    return NULL;
}

int GenerateUniqueCommentID()
{
    static int currentMaxID = 0;
    currentMaxID++;
    return currentMaxID;
}

void DeleteCommentNode(Address node)
{
    if (node == NULL)
    {
        return NULL;
    }

    // Hapus semua anak terlebih dahulu
    Address child = node->firstChild;
    while (child != NULL)
    {
        Address nextChild = child->nextSibling;
        DeleteCommentNode(child);
        child = nextChild;
    }

    // Setelah semua anak dihapus, hapus node itu sendiri
    free(node);
}

void DeallocateComment(Address node)
{
    if (node == NULL)
    {
        return;
    }
    // Hapus anak
    DeleteCommentNode(node->firstChild);

    // Hapus saudara
    DeallocateComment(node->nextSibling);

    // Hapus node itu sendiri
    free(node);
}

static Address DetachComment(Address *pNode, int target_id)
{
    // Basis: pohon kosong/ujung rantai
    if (*pNode == NULL)
    {
        return NULL;
    }

    Address currentNode = *pNode;

    // Jika node saat ini adalah target
    if (currentNode->data.comment_id == target_id)
    {
        // Lepaskan node dari rantai
        *pNode = currentNode->nextSibling;
        currentNode->nextSibling = NULL; // Putuskan hubungan dengan saudara
        return currentNode;
    }

    // Cari di anak lalu kirim alamat dari pointer firstChild
    Address detached = DetachComment(&(currentNode->firstChild), target_id);
    if (detached != NULL)
        return detached;

    // Lanjut ke saudara lalu kirim alamat dari pointer nextSibling
    return DetachComment(&(currentNode->nextSibling), target_id);
}

boolean RemoveComment(CommentTree *root, int id)
{
    if (root == NULL || *root == NULL)
    {
        return false; // Pohon kosong
    }

    Address targetNode = DetachComment(root, id);
    if (targetNode == NULL)
    {
        return false; // Node dengan id tidak ditemukan
    }
    DeallocateComment(targetNode);
    return true; // Penghapusan berhasil
}