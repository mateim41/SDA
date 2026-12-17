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
        Insert(r, a);
    Remove(r, 25);
    SRD(r);
    std::cout<<"\n";

    DeleteBST(r);
    return 0;
}