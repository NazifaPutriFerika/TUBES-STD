#include "kurir.h"

void createList(List &L) {
    L.first = nullptr;
}

void insertFirst(List &L, int x) {
    Node* p = new Node{x, L.first};
    L.first = p;
}

void printList(List L) {
    for (Node* p = L.first; p != nullptr; p = p->next) {
        cout << p->info << " ";
    }
    cout << endl;
}
