#include <iostream>
#include "minHeap.h"

using namespace std;

int main() {
    Heap h(11);
    h.enqueue(3);
    h.enqueue(2);
    h.enqueue(15);
    h.enqueue(5);
    h.enqueue(4);
    h.enqueue(45);

    int size = h.getSize();
    for (int i = 0; i < size; ++i) {
        cout << h.dequeue() << " ";
    }
    return 0;
}
