#include "commenting.h"
#include <stdio.h>

void CreateCommentTree(CommentTree *root)
{
    *root = NULL;
}

Address AlokasiCommentNode(Comment data)
{
    Address p = (Address)malloc(sizeof(NodeTree));
    if (p != NULL)
    {
        p->data = data;
        p->firstChild = NULL;
        p->nextSibling = NULL;
    }
    return p;
}

// Hapus node ini dan turunannya, tidak menghapus saudara
void DeallocateCommentNode(Address node)
{
    if (node == NULL)
        return;

    Address child = node->firstChild;
    while (child != NULL)
    {
        Address nextChild = child->nextSibling;
        child->nextSibling = NULL;
        DeallocateCommentNode(child);
        child = nextChild;
    }

    free(node);
}

Address TreeSearchNode(CommentTree root, int id)
{
    if (root == NULL)
        return NULL;

    if (root->data.comment_id == id)
        return root;

    Address inChild = TreeSearchNode(root->firstChild, id);
    if (inChild != NULL)
        return inChild;

    return TreeSearchNode(root->nextSibling, id);
}

void TreeInsertComment(CommentTree *root, Comment data, int parent_id)
{
    Address newNode = AlokasiCommentNode(data);
    if (newNode == NULL)
        return;

    if (parent_id == -1)
    {
        if (*root == NULL)
        {
            *root = newNode;
        }
        else
        {
            Address temp = *root;
            while (temp->nextSibling != NULL)
            {
                temp = temp->nextSibling;
            }
            temp->nextSibling = newNode;
        }
    }
    else
    {
        Address parentNode = TreeSearchNode(*root, parent_id);
        if (parentNode != NULL)
        {
            if (parentNode->firstChild == NULL)
            {
                parentNode->firstChild = newNode;
            }
            else
            {
                Address temp = parentNode->firstChild;
                while (temp->nextSibling != NULL)
                {
                    temp = temp->nextSibling;
                }
                temp->nextSibling = newNode;
            }
        }
        else
        {
            free(newNode);
        }
    }
}

// helper untuk melepas node dari pohon
static Address DetachComment(Address *pNode, int target_id)
{
    if (*pNode == NULL)
        return NULL;

    Address currentNode = *pNode;

    if (currentNode->data.comment_id == target_id)
    {
        *pNode = currentNode->nextSibling;
        currentNode->nextSibling = NULL;
        return currentNode;
    }

    Address detached = DetachComment(&(currentNode->firstChild), target_id);
    if (detached != NULL)
        return detached;

    return DetachComment(&(currentNode->nextSibling), target_id);
}

boolean TreeRemoveComment(CommentTree *root, int delete_id)
{
    if (root == NULL || *root == NULL)
        return false;

    Address targetNode = DetachComment(root, delete_id);

    if (targetNode == NULL)
        return false;

    DeallocateCommentNode(targetNode);
    return true;
}