#ifndef LISTS_LINKEDLIST_H
#define LISTS_LINKEDLIST_H
#include <stdexcept>

class LinkedList;
class Node {
private:
    Node(int data);

    friend LinkedList;
    int data;
    Node* next;
};

Node::Node(int newData) {
    data = newData;
}

class LinkedList {
public:
    LinkedList();

    ~LinkedList();
// add one item to the end
    void append(int value);

    void insert(int value, int index);

    int get(int index);

    void remove(int index);

private:
    Node * head, * tail;
};

LinkedList::LinkedList() {
    head = nullptr;
    tail = nullptr;
}

LinkedList::~LinkedList() {

}

void LinkedList::append(int value) {

}

void LinkedList::insert(int value, int index) {
    Node * newNode = new Node(value);

    if(head == nullptr){ // start case
        head = newNode;
        tail = newNode;
    }
    else{
        Node * currNode = head;
        for (int i = 0; i < index - 1; ++i) {
            if(currNode == nullptr){
                throw std::out_of_range("Index out of range");
            }
            currNode = currNode->next;
        }
        if(index == 0){ // head case
            newNode->next = head;
            head = newNode;
        }
        if(currNode == tail){ // tail case
            currNode->next = newNode;
            tail = newNode;
        }
        else{ // middle case
            Node * tempNode = currNode->next;
            currNode->next = newNode;
            newNode->next = tempNode;
        }

    }
}

int LinkedList::get(int index) {
    Node * currNode = head;
    for (int i = 0; i < index; ++i) {
        if(currNode == nullptr){
            throw std::out_of_range("Index out of range");
        }
        currNode = currNode->next;
    }
    return currNode->data;
}

void LinkedList::remove(int index) {

}

#endif //LISTS_LINKEDLIST_H
