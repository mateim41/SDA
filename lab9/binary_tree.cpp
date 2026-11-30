#include <iostream>
#include <algorithm>
#include <stack>
#include <cstring>
#include <memory>
#include "binary_tree.hpp"

void RSD(Arbore *&r) // preordine
{
    if (r)
    {
        std::cout << r->data << " ";
        RSD(r->st);
        RSD(r->dr);
    }
}

void SRD(Arbore *&r) // inordine
{
    if (r)
    {
        SRD(r->st);
        std::cout << r->data << " ";
        SRD(r->dr);
    }
}

void SDR(Arbore *&r) // postordine
{
    if (r)
    {
        SDR(r->st);
        SDR(r->dr);
        std::cout << r->data << " ";
    }
}

int Depth(const Arbore *const &r)
{
    if (!r)
        return 0;
    return std::max(1 + Depth(r->st), 1 + Depth(r->dr));
}

int NrNoduri(const Arbore *const &r)
{
    if (!r)
        return 0;
    return 1 + NrNoduri(r->st) + NrNoduri(r->dr);
}

int NrFrunze(const Arbore *const &r)
{
    if (r)
    {
        if (!r->st && !r->dr)
            return 1;
    }
    else
        return 0;
    return NrFrunze(r->st) + NrFrunze(r->dr);
}

void DeleteArbore(Arbore *&r)
{
    if (r->st)
        DeleteArbore(r->st);
    if (r->dr)
        DeleteArbore(r->dr);
    if (r)
    {
        delete r;
        r = nullptr;
    }
}

void DisplayWithIndent(const Arbore *r, unsigned int nivel)
{
    if (r) // RSD - preordine
    {
        for (int i = 0; i < nivel; i++)
            std::cout << " ";
        std::cout << r->data << '\n';
        DisplayWithIndent(r->st, nivel + 1);
        DisplayWithIndent(r->dr, nivel + 1);
    }
}

char max = (char)0b00000000;
void MaximSubarbore(const Arbore *r)
{
    if (r) // RSD - preordine
    {
        if (r->data > max)
            max = r->data;
        MaximSubarbore(r->st);
        MaximSubarbore(r->dr);
    }
}

char min = (char)0b01111111; // primul bit este de semn
void MinimSubarbore(const Arbore *r)
{
    if (r)
    {
        if (r->data < min)
            min = r->data;
        MinimSubarbore(r->st);
        MinimSubarbore(r->dr);
    }
}

char NodMaxim(const Arbore *const &r)
{
    max = (char)0b00000000;
    MaximSubarbore(r);
    return max;
}

char NodMinim(const Arbore *const &r)
{
    min = (char)0b01111111;
    MinimSubarbore(r);
    return min;
}
// toate nodurile care au valoarea din radacina mai mare decat subarborii descendenti
int Afiseaza_Radacina_Mai_Mare_Decat_Subarbori(const Arbore *r)
{
    if (r)
    {
        char valMax = NodMaxim(r);                 // va cauta in subarborii stang si drept
        if (valMax == r->data && (r->st || r->dr)) // nu afisez un nod fara fii
        {
            std::cout << r->data << " ";
        }
        Afiseaza_Radacina_Mai_Mare_Decat_Subarbori(r->st);
        Afiseaza_Radacina_Mai_Mare_Decat_Subarbori(r->dr);
        return 1;
    }
    else
        return 0;
}

// toate nodurile pt care (toate valorile din SAS) < (toate valorile din SAD)
int Afiseaza_Radacina_SAS_Mai_Mici_SAD(const Arbore *r)
{
    if (r)
    {
        if ((NodMaxim(r->st) < NodMinim(r->dr)) && (r->st && r->dr)) // ca sa existe un subarbore
        {
            std::cout << r->data << " ";
        }
        Afiseaza_Radacina_SAS_Mai_Mici_SAD(r->st);
        Afiseaza_Radacina_SAS_Mai_Mici_SAD(r->dr);
        return 1;
    }
    else
        return 0;
}

void Mirror(Arbore *&r)
{
    if (r)
    {
        Node *aux = r->st;
        r->st = r->dr;
        r->dr = aux;
        Mirror(r->st);
        Mirror(r->dr);
    }
}

bool IsOperator(const char &c)
{
    return strchr("+-*/()", c) ? true : false;
}

// 123*54/9*-2/+4-6-
Arbore *TransformRPN_ToBinaryTree(std::string_view post_fixed)
{
    Arbore *r = nullptr;
    std::stack<Node *> s;
    for (auto &&c : post_fixed)
    {
        if (!IsOperator(c))
        {
            Node *temp = new Node;
            temp->data = c;
            s.push(temp);
            // s.emplace(new Node(c));
            // s.emplace(c) imi creeaza un Node static, nu alocat dinamic
        }
        else
        {
            Node *nr2 = s.top();
            s.pop();
            Node *nr1 = s.top();
            s.pop();

            Node *p = new Node;
            p->data = c;
            p->st = nr1;
            p->dr = nr2;

            s.push(p);
        }
    }

    r = s.top();
    s.pop();
    return r;
}
