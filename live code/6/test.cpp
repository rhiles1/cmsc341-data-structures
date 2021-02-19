#include <iostream>
#include <assert.h>
#include "LinkedList.h"
using namespace std;
int main() {
    LinkedList list;
    for (int i = 0; i < 100; ++i) {
        list.prepend(i);
    }
    for (int i = 0; i < 100; ++i) {
        assert(list.get(i) == 99 - i);
    }
    int i = 0;
    for (LinkedList::Iterator itr = list.begin(); itr != list.end(); itr++) {
        assert(*itr == list.get(i));
        i++;
    }
}