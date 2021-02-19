#ifndef H2_LINKEDLIST_H
#define H2_LINKEDLIST_H

#include <stdexcept>

using namespace std;

template <class T>
class LinkedList;

template <class T>
class Node {
private:
    friend LinkedList<T>;
    Node *m_next;
    T m_data;
};

template <class T>
class LinkedList {
public:
    LinkedList();
    ~LinkedList();

    void prepend(T data);
    T get(int index);

    class Iterator {
    public:
        Iterator(Node<T> * node);
        Iterator operator++(int ignore);
        bool operator==(Iterator rhs);
        bool operator!=(Iterator rhs);
        T operator*();
    private:
        // add whatever you need here
        Node<T> * current;
    };

    Iterator begin();
    Iterator end(); // this gives you an iterator that points PAST the end of the linked list (not the last value)
private:
    Node<T> *m_head;
};

template <class T>
LinkedList<T>::Iterator::Iterator(Node<T> * node) {
    // Implement this
    current = node;
}

template <class T>
typename LinkedList<T>::Iterator LinkedList<T>::Iterator::operator++(int ignore) {
    // Implement this
    current = current->m_next;
    Iterator returnIterator = *this;
    return returnIterator;
}

template <class T>
bool LinkedList<T>::Iterator::operator==(LinkedList::Iterator rhs) {
    // Implement this
    return current == rhs.current;
}

template <class T>
T LinkedList<T>::Iterator::operator*() {
    // Implement this
    return current->m_data;
}

template <class T>
bool LinkedList<T>::Iterator::operator!=(LinkedList<T>::Iterator rhs) {
    // Implement this
    return current != rhs.current;
}

template <class T>
LinkedList<T>::LinkedList() {
    m_head = nullptr;
}

template <class T>
LinkedList<T>::~LinkedList() {
    Node<T> *current = m_head;
    while (current != nullptr) {
        Node<T> *deleter = current;
        current = current->m_next;
        delete deleter;
    }
}

template <class T>
T LinkedList<T>::get(int index) {
    Node<T> *current = m_head;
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

template <class T>
void LinkedList<T>::prepend(T data) {
    Node<T> *node = new Node<T>();
    node->m_data = data;
    node->m_next = m_head;
    m_head = node;
}

template <class T>
typename LinkedList<T>::Iterator LinkedList<T>::begin() {
    // Implement this
    return Iterator(m_head);
}

template <class T>
typename LinkedList<T>::Iterator LinkedList<T>::end() {
    // Implement this
    return Iterator(nullptr);
}

//TODO: remove typename and check on GL
#endif //H2_LINKEDLIST_H
