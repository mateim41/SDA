#include <iostream>
#include <string>
#include <string_view>
#include "binary_tree.hpp"
#include "polish_notation.hpp"

int main()
{
    // Arbore<int> *rad = nullptr;
    // Insert(rad, 1);        // cap
    // Insert(rad, 2, false); // dr
    // Insert(rad, 3);        // st
    // Insert(rad, 4);        // st
    // Insert(rad, 5, false); // dr
    // SRD(rad);
    // Node<int> *p = new Node<int>;
    // p->data = 1;
    // rad = p;
    // p = nullptr;

    // p = new Node<int>;
    // p->data = 2;
    // rad->st = p;
    // p = nullptr;

    // p = new Node<int>;
    // p->data = 3;
    // rad->dr = p;
    // p = nullptr;

    // p = new Node<int>;
    // p->data = 4;
    // rad->st->st = p;
    // p = nullptr;

    // p = new Node<int>;
    // p->data = 5;
    // rad->st->dr = p;
    // p = nullptr;

    // p = new Node<int>;
    // p->data = 6;
    // rad->dr->st = p;
    // p = nullptr;

    // p = new Node<int>;
    // p->data = 7;
    // rad->dr->dr = p;
    // p = nullptr;

    // p = new Node<int>;
    // p->data = 8;
    // rad->st->st->st = p;
    // p = nullptr;

    // std::cout << Depth(rad) << "\n";
    // DeleteArbore(rad);

    // Arbore<char> *r = creareArbore();
    // SRD(r);
    // std::cout << "\n";
    // SDR(r);
    // std::cout << "\n";
    // std::cout << Depth(r) << "\n"
    //           << NrFrunze(r) << "\n"
    //           << NrNoduri(r) << "\n";
    // DeleteArbore(r);

    // int _ = 0;
    // Arbore<int> *r = creareArbore(_);

    // Arbore<char> *r = creareArbore();
    // RSD(r);
    // H(A(C, F), B(A, J(F, U(C, K(M, E)))))

    Arbore *r = creareArbore();
    RSD(r);
    std::cout << "\n";
    SRD(r);
    std::cout << "\n"
              << Depth(r) << "\n"
              << NrNoduri(r) << "\n"
              << NrFrunze(r) << "\n";
    std::cout << NodMaxim(r) << " " << NodMinim(r) << "\n\n";

    Afiseaza_Radacina_Mai_Mare_Decat_Subarbori(r);
    std::cout << "\n";
    Afiseaza_Radacina_SAS_Mai_Mici_SAD(r);
    std::cout << "\n\n";
    DisplayWithIndent(r);
    DeleteArbore(r);

    std::string expresie = "1 + (2 * 3 - 5 / 4 * 9) / 2 - 4 - 6";
    std::string post = ConvertToPostFixed(expresie);
    Arbore *root_rpn = TransformRPN_ToBinaryTree(post);
    RSD(root_rpn);

    DeleteArbore(root_rpn);
    return 0;
}