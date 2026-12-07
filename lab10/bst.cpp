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
        // Node *current = r;
        Node *temp = RemoveGreatest(r->st); // imi scoate din arbore, dar nu imi da delete
        // r->st = current->st;
        // r->dr = current->dr;
        // delete current;
        r->key = temp->key;
        delete temp;
    }
    else
    {
        Node *temp = r;
        r = (r->st) ? r->st : r->dr;
        delete temp;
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

Node *RemoveGreatest_iterativ(BST *&r)
{
    // maximul intr-un arbore binar de cautare
    // se afla mereu in coltul din dreapta jos al arborelui
    auto p = r;
    Node *prev = nullptr;
    while (p->dr)
    {
        prev = p;
        p = p->dr;
    }
    if (!prev)
        r = p->st;
    else
        prev->dr = p->st;
    return p;
}

void DeleteRoot_iterativ(BST *&r)
{
    if (!r->st && !r->dr)
    {
        delete r;
        r = nullptr;
    }
    else if (r->st && r->dr)
    {
        // imi scotea din arbore cel mai mare element din partea stanga pentru
        // a-l scoate de acolo si a-l pune in locul nodului curent
        Node *temp = RemoveGreatest_iterativ(r->st);
        r->key = temp->key;
        delete temp;

        // Node* current = r;
        // r = RemoveGreatest_iterativ(r->st);
        // r->st = current->st;
        // r->dr = current->dr;
        // delete current;
    }
    else
    {
        Node *temp = r;
        r = (r->st) ? r->st : r->dr;
        delete temp;
    }
}
void Remove_iterativ(BST *&r, int x)
{
    Node *p = r;
    while (p)
    {
        if (x < p->key)
            p = p->st;
        else if (x > p->key)
            p = p->dr;
        else
            break;
    }
    if (!p)
    {
        std::cout << std::format("Eroare: nodul {} nu exista!\n", x);
        return;
    }
    else
        DeleteRoot_iterativ(p);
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