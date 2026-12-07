#include <iostream>
#include <format>
#include <fstream>
#include "bst.hpp"

int main()
{
    std::ifstream file("input.txt");

    int a = 1;
    BST *r = nullptr;
    while (file >> a && a != 0)
        Insert_iterativ(r, a);
    Node *p = Search(r, 30);
    if (p)
        std::cout << std::format("Nod {}", p->key) << "\n";
    Remove_iterativ(r,30);
    RSD(r);

    DeleteBST(r);
    return 0;
}