#if !defined(BST_HPP)
#define BST_HPP

struct Node
{
    int key;
    Node *st = nullptr, *dr = nullptr;
};
#define BST Node
void RSD(const BST *r);
void SRD(const BST *r);
void SDR(const BST *r);
void Insert(BST *&r, int x);
Node *Search(BST *&r, int x);
Node *RemoveGreatest(BST *&r);
void DeleteRoot(BST *&r);
void Remove(BST *&r, int x);
void DeleteBST(BST *&r);

void Insert_iterativ(BST *&r, int x);
Node *Search_iterativ(BST *r, int x);
Node *RemoveGreatest_iterativ(BST *&r);
Node *DeleteRoot_iterativ(BST *&r);
void Remove_iterativ(BST *&r, int x);
#endif // BST_HPP
