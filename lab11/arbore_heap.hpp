#if !defined(ARBORE_HEAP_HPP)
#define ARBORE_HEAP_HPP

// MaxHeap

void Insert(int *&vec, int &idx, int x);
void Remove(int *&vec, int &idx); // Retrogradare

void CreateHeap1(int *&vec, int n);  // de jos in sus cu insert
void Retro(int *&vec, int n, int idx);
void CreateHeap2(int *&vec, int n); // de sus in jos cu remove
void HeapSort(int *&vec, int n);

#endif // ARBORE_HEAP_HPP