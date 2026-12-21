#ifndef KURIR_H
#define KURIR_H
#include <iostream>
using namespace std;

struct Node {
    int info;
    Node* next;
};

struct List {
    Node* first;
};

void createList(List &L);
void insertFirst(List &L, int x);
void printList(List L);

#endif
