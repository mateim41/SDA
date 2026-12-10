#include <iostream>
#include <fstream>
#include <format>
#include "bst.hpp"

int main()
{
    Node *r = nullptr;
    std::ifstream file("input.txt");
    int a = -1;
    while (file >> a && a != 0)
        Insert_iterativ(r, a);
    Remove_iterativ(r, 26);
    SRD(r);

    DeleteBST(r);
    return 0;
}