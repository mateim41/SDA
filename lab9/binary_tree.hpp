#if !defined(BINARYTREE_HPP)
#define BINARYTREE_HPP

#include <iostream>

struct Node
{
	char data;
	Node *st = nullptr, *dr = nullptr;
};

#define Arbore Node

void RSD(Arbore *&r); // preordine
void SRD(Arbore *&r); // inordine
void SDR(Arbore *&r); // postordine
int Depth(const Arbore *const &r);
int NrNoduri(const Arbore *const &r);
int NrFrunze(const Arbore *const &r);
Node *creareArbore();
void DeleteArbore(Arbore *&r);
void DisplayWithIndent(const Arbore *r, unsigned int nivel = 0);

// C++ converts Node* to const Node* which creates a temporary pointer
// a reference cannot bind to a temporary variable but
// it can to a const pointer

char NodMaxim(const Arbore *const &r);
char NodMinim(const Arbore *const &r);
int Afiseaza_Radacina_Mai_Mare_Decat_Subarbori(const Arbore *r);

/*
	Să se afișeze toate nodurile pentru care toate valorile conținute în subarborele
	stâng sunt mai mici decât toate valorile conținute în subarborele drept.
*/
int Afiseaza_Radacina_SAS_Mai_Mici_SAD(const Arbore *r);
void Mirror(Arbore *&r);
Arbore *TransformRPN_ToBinaryTree(std::string_view post_fixed);

#endif // BINARYTREE_HPP
