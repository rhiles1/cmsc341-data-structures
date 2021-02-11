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
    next = nullptr;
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

    void reverse();

private:
    Node * head, * tail;
};

LinkedList::LinkedList() {
    head = nullptr;
    tail = nullptr;
}

LinkedList::~LinkedList() {
    Node * currNode = head;
    while(currNode != nullptr) {
        Node * nextNode = currNode->next;
        delete currNode;
        currNode = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}

void LinkedList::append(int value) {
    if(head == nullptr) { // empty list case
        head = new Node(value);
        tail = head;
    }
    else{ // non-empty list case
        tail->next = new Node(value);
        tail = tail->next;
    }
}

void LinkedList::insert(int value, int index) {
    if(head == nullptr){ // empty list case
        Node * newNode = new Node(value);
        head = newNode;
        tail = newNode;
    }
    else{
        Node * currNode = head;
        for (int i = 0; i < index - 1; ++i) { // gives use the node before the index
            currNode = currNode->next;
            if(currNode == nullptr){ // need to check after node has been incremented bc this is the node before the new one
                throw std::out_of_range("Index out of range");
            }
        }
        if(index == 0){ // head case
            Node * newNode = new Node(value);
            newNode->next = head;
            head = newNode;
        }
        else if(currNode == tail){ // tail case
            Node * newNode = new Node(value);
            currNode->next = newNode;
            tail = newNode;
        }
        else{ // middle case
            Node * newNode = new Node(value);
            Node * tempNode = currNode->next;
            currNode->next = newNode;
            newNode->next = tempNode;
        }
    }
}

int LinkedList::get(int index) {
    Node * currNode = head;
    for (int i = 0; i < index; ++i) {
        currNode = currNode->next;
        if(currNode == nullptr){
            throw std::out_of_range("Index out of range");
        }
    }
    if (currNode != nullptr) return currNode->data; // guards when list is empty & index = 0
    else throw std::out_of_range("Index out of range");
}

void LinkedList::remove(int index) {
    if(head != nullptr){ // guards against empty list w/ index != 0
        Node * currNode = head;
        for (int i = 0; i < index - 1; ++i) { // gives use the node before the index
            currNode = currNode->next;
            if(currNode == nullptr){ // need to check after node has been incremented bc this is the node before the new one
                throw std::out_of_range("Index out of range");
            }
        }
        if(index == 0){ // head case
            head = currNode->next;
            delete currNode;
        }
        else if(currNode->next == tail){ // tail case
            tail = currNode;
            delete currNode->next;
            currNode->next = nullptr;
        }
        else{ // middle case
            if(currNode->next == nullptr){ // guards against non-empty list w/ index = 1
                throw std::out_of_range("Index out of range");
            }
            Node * tempNode = currNode->next;
            currNode->next = currNode->next->next;
            delete tempNode;
        }
    }
    else{
        throw std::out_of_range("LL is empty! ");
    }
}

void LinkedList::reverse() {
    Node * currNode = head;
    Node * beforeCurrNode = nullptr;
    Node * afterCurrNode = head->next;
    tail = head;
    while(currNode != nullptr){
        afterCurrNode = currNode->next;

        currNode->next = beforeCurrNode;

        beforeCurrNode = currNode;
        currNode = afterCurrNode;
    }
    head = beforeCurrNode;
}

#endif //LISTS_LINKEDLIST_H