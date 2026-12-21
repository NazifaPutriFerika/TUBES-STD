#include "tubes.h"

int main() {
    List L;
    createList(L);
    insertFirst(L, 10);
    insertFirst(L, 20);
    printList(L);
    return 0;
}