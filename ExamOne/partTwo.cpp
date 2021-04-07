#include <iostream>

using namespace std;

class Node {
public:
    Node(int data);

    Node *_next = nullptr;
    int _data = -1;
};

Node::Node(int data) : _data(data) {}

void step(Node *&ptr, int hops);

int main() {
    Node *node = new Node(40);
    Node *curr = node;
    for (int i = 0; i < 10; ++i) {
        curr->_next = new Node(i);
        curr = curr->_next;
    }
    curr = node;
    step(curr, 2);
    cout << curr->_data << " <-- should be 1" << endl;
    //I'm not going to delete things to save space for the exam
}

void step(Node *&ptr, int hops) {
    for (int i = 0; i < hops; ++i) {
        if (ptr != nullptr) {
            ptr = ptr->_next;
        } else {
            throw range_error("beyond end of the list");
        }
    }
}