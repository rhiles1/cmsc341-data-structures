#include <iostream>

using namespace std;

class Node {
public:
    Node() {
        _left = nullptr;
        _right = nullptr;
        m_size = 0;
    }
    int m_size;
    Node *_left;
    Node *_right;
};

int main() {
    {

    }
    exit(10);
    {
        // code one => invalid read
        Node * testOne = new Node();
        testOne->_left->_left->m_size++;

        // code two => invalid write
        int * testTwo = nullptr;
        * testTwo = 424324;

        // code three => invalid jump
        int testThree[5];
        for (int i = 0; i < 23; ++i) {
            testThree[i]++;
        }

        return 0;
    }

}
