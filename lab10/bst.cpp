#include <iostream>
#include <format>
#include <exception>
#include <stdexcept>
#include "bst.hpp"

void RSD(const BST *r) // preordine
{
    if (r)
    {
        std::cout << r->key << " ";
        RSD(r->st);
        RSD(r->dr);
    }
}

void SRD(const BST *r) // inordine
{
    if (r)
    {
        SRD(r->st);
        std::cout << r->key << " ";
        SRD(r->dr);
    }
}

void SDR(const BST *r) // postordine
{
    if (r)
    {
        SDR(r->st);
        SDR(r->dr);
        std::cout << r->key << " ";
    }
}

void Insert(BST *&r, int x)
{
    if (!r)
    {
        Node *p = new Node;
        p->key = x;
        r = p;
    }
    else if (x < r->key)
        Insert(r->st, x);
    else if (x > r->key)
        Insert(r->dr, x);
}

void Insert_iterativ(BST *&r, int x)
{
    if (!r)
    {
        Node *p = new Node;
        p->key = x;
        r = p;
    }
    else
    {
        Node *p = r;
        Node *prev = nullptr;
        while (p)
        {
            prev = p;
            if (x < p->key)
                p = p->st;
            else
                p = p->dr;
        }
        Node *elem = new Node;
        elem->key = x;
        if (x < prev->key)
        {
            prev->st = elem;
        }
        else
            prev->dr = elem;
    }
}

Node *Search(BST *r, int x)
{
    if (!r)
        return nullptr;
    else if (r->key == x)
        return r;
    else if (x < r->key)
        return Search(r->st, x);
    else
        return Search(r->dr, x);
}

Node *Search_iterativ(BST *r, int x)
{
    Node *p = r;
    Node *prev = p;
    while (p)
    {
        if (p->key == x)
            return p;
        else if (p->key < x)
            p = p->dr;
        else
            p = p->st;
    }
    return nullptr;
}

// detaseaza nodul cel mai mare si il returneaza
Node *RemoveGreatest(BST *&r)
{
    if (!r->dr)
    {
        Node *p = r;
        r = r->st;
        return p;
    }
    else
        return RemoveGreatest(r->dr);
}

void DeleteRoot(BST *&r)
{
    if (!r->st && !r->dr)
    {
        delete r;
        r = nullptr;
    }
    else if (r->st && r->dr)
    {
        Node *temp = RemoveGreatest(r->st); // imi scoate din arbore, dar nu imi da delete
        r->key = temp->key;
        delete temp;
    }
    else
    {
        if (r->st)
        {
            r->key = r->st->key;
            delete r->st;
            r->st = nullptr;
        }
        else if (r->dr)
        {
            r->key = r->dr->key;
            delete r->dr;
            r->dr = nullptr;
        }
    }
}
void Remove(BST *&r, int x)
{
    if (!r)
    {
        std::cout << std::format("Eroare: valoare {} nu exista in arbore!", x) << "\n";
        return;
    }
    else
    {
        if (x < r->key)
            Remove(r->st, x);
        else if (x > r->key)
            Remove(r->dr, x);
        else
            DeleteRoot(r);
    }
}

void DeleteBST(BST *&r)
{
    if (r->st)
        DeleteBST(r->st);
    if (r->dr)
        DeleteBST(r->dr);
    if (r)
    {
        delete r;
        r = nullptr;
    }
}

Node *RemoveGreatest_iterativ(BST *r)
{
    return nullptr;
}

void DeleteRoot_iterativ(BST *&r)
{
}

void Remove_iterativ(BST *&r, int x)
{
}
