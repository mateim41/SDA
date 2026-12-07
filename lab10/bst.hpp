#if !defined(BST_HPP)
#define BST_HPP

struct Node
{
    int key;
    Node *st = nullptr, *dr = nullptr;
};

#define BST Node

// insert, search, remove - binary search tree
void RSD(const BST *r); // preordine
void SRD(const BST *r); // inordine
void SDR(const BST*r); // postordine
void Insert(BST *&r, int x);
Node *Search(BST *r, int x);
Node *RemoveGreatest(BST *&r);
void DeleteRoot(BST *&r);
void Remove(BST *&r, int x);
void DeleteBST(BST *&r);

void Insert_iterativ(BST*&r, int x);
Node *Search_iterativ(BST *r, int x);
Node *RemoveGreatest_iterativ(BST *&r);
void DeleteRoot_iterativ(BST *&r);
void Remove_iterativ(BST *&r, int x);

#endif // BST_HPP
