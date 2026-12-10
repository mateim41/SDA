#include <iostream>
#include <format>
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
    else
        Insert(r->dr, x);
}

Node *Search(BST *&r, int x)
{
    if (!r)
    {
        std::cerr << std::format("Eroare: nodul {} nu exista!", x);
        return nullptr;
    }
    if (x < r->key)
        return Search(r->st, x);
    else
        return Search(r->dr, x);
}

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
        Node *greatest = RemoveGreatest(r->st); // iau cel mai mare nod din SAS si inlocuiesc nodul curent
        Node *temp = r;
        greatest->st = r->st;
        greatest->dr = r->dr;
        r = greatest;

        delete temp;
        temp = nullptr;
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
        std::cerr << std::format("Eroare: nodul {} nu exista!", x);
        return;
    }
    if (x < r->key)
        Remove(r->st, x);
    else if (x > r->key)
        Remove(r->dr, x);
    else
        DeleteRoot(r);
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
            // else if (x == p.key) { std::cerr<<"Eroare\n"; return; }
        }

        Node *temp = new Node;
        temp->key = x;
        if (x < prev->key)
            prev->st = temp;
        else if (x > prev->key)
            prev->dr = temp;
    }
}

Node *Search_iterativ(BST *r, int x)
{
    Node *p = r;
    while (p)
    {
        if (p->key == x)
            return p;
        else if (x > p->key)
            p = p->dr;
        else
            p = p->st;
    }
    return nullptr;
}

Node *RemoveGreatest_iterativ(BST *&r)
{
    Node *p = r;
    Node *prev = nullptr;
    while (p->dr)
    {
        prev = p;
        p = p->dr;
    }
    if (!prev) // radacina e nodul maxim
        r = p->st;
    else
        prev->dr = p->st;
    return p;
}
Node *DeleteRoot_iterativ(BST *&r)
{
    if (!r->st && !r->dr)
    {
        delete r;
        r = nullptr;
    }
    else if (r->st && r->dr)
    {
        Node *greatest = RemoveGreatest_iterativ(r->st);
        Node *temp = r;
        greatest->st = r->st;
        greatest->dr = r->dr;
        r = greatest;

        delete temp;
        temp = nullptr;
    }
    else
    {
        Node *temp = r;
        r = (r->st) ? r->st : r->dr;
        delete temp;
    }
    return r;
}
void Remove_iterativ(BST *&r, int x)
{
    Node *p = r;
    Node *prev = nullptr;
    while (p->key != x)
    {
        prev = p;
        if (x < p->key)
            p = p->st;
        else
            p = p->dr;
    }
    bool isLeft = false;
    if (x == prev->st->key)
        isLeft = true;
    if (p)
    {
        Node *temp = DeleteRoot_iterativ(p); // returnez nodul nou dupa modificare
        if (prev)                            // am dat delete la alt nod decat radacina
        {
            if (isLeft)
                prev->st = temp;
            else
                prev->dr = temp;
        }
    }
    else
        std::cerr << std::format("Eroare: nodul {} nu exista\n", x);
}