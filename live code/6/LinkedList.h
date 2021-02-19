#ifndef H2_LINKEDLIST_H
#define H2_LINKEDLIST_H

#include <stdexcept>

using namespace std;

class LinkedList;

class Node {
private:
    friend LinkedList;
    Node *m_next;
    int m_data;
};

class LinkedList {
public:
    LinkedList();
    ~LinkedList();

    void prepend(int data);
    int get(int index);

    class Iterator {
    public:
        Iterator(Node * node);
        Iterator operator++(int ignore);
        bool operator==(Iterator rhs);
        bool operator!=(Iterator rhs);
        int operator*();
    private:
        // add whatever you need here
        Node * current;
    };

    Iterator begin();
    Iterator end(); // this gives you an iterator that points PAST the end of the linked list (not the last value)
private:
    Node *m_head;
};

LinkedList::Iterator::Iterator(Node * node) {
    // Implement this
}

LinkedList::Iterator LinkedList::Iterator::operator++(int ignore) {
    // Implement this
}

bool LinkedList::Iterator::operator==(LinkedList::Iterator rhs) {
    // Implement this
}

int LinkedList::Iterator::operator*() {
    // Implement this
}

bool LinkedList::Iterator::operator!=(LinkedList::Iterator rhs) {
    // Implement this
}

LinkedList::LinkedList() {
    m_head = nullptr;
}

LinkedList::~LinkedList() {
    Node *current = m_head;
    while (current != nullptr) {
        Node *deleter = current;
        current = current->m_next;
        delete deleter;
    }
}

int LinkedList::get(int index) {
    Node *current = m_head;
    if (index < 0) {
        throw range_error("Index out of bounds.");
    }
    for (int i = 0; i < index; i++) {
        if (current == nullptr) {
            throw range_error("Index out of bounds.");
        }
        current = current->m_next;
    }
    return current->m_data;
}

void LinkedList::prepend(int data) {
    Node *node = new Node();
    node->m_data = data;
    node->m_next = m_head;
    m_head = node;
}

LinkedList::Iterator LinkedList::begin() {
    // Implement this
}

LinkedList::Iterator LinkedList::end() {
    // Implement this
}


#endif //H2_LINKEDLIST_H