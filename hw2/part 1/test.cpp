#include <iostream>
#include <assert.h>
#include "LinkedList.h"
using namespace std;

int main() {
    {
        LinkedList<int> list;
        for (int i = 0; i < 100; ++i) {
            list.prepend(i);
        }
        for (int i = 0; i < 100; ++i) {
            assert(list.get(i) == 99 - i);
        }
        int i = 0;
        for (LinkedList<int>::Iterator itr = list.begin(); itr != list.end(); itr++) {
            assert(*itr == list.get(i));
            i++;
        }
    }
    { // test w/ string
        LinkedList<string> list;
        for (int i = 0; i < 100; ++i) {
            list.prepend(to_string(i));
        }
        for (int i = 0; i < 100; ++i) {
            assert(list.get(i) == to_string(99 - i));
        }
        int i = 0;
        for (LinkedList<string>::Iterator itr = list.begin(); itr != list.end(); itr++) {
            assert(*itr == to_string(99 - i));
//            cout << *itr << list.get(i) << endl;
            i++;
        }
    }

}