#ifndef LISTS_LINKEDLIST_H
#define LISTS_LINKEDLIST_H
class LinkedList;
class Node {
private:
    Node(int data);

    friend LinkedList;
    int data;
    Node* next;
};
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

int LinkedList::get(int index) {
    Node * currNode = head;
    for (int i = 0; i < index; ++i) {
        currNode = currNode->next;
    }
    return currNode->data;
}

void LinkedList::insert(int value, int index) {
    Node * newNode = new Node(value);

    if(head == nullptr){
        head = newNode;
        tail = newNode;
    }
    else{
        Node * currNode = head;
        for (int i = 0; i < index; ++i) {
            currNode = currNode->next;
        }

        currNode->next = newNode;
        tail = newNode;
    }
}

#endif //LISTS_LINKEDLIST_H
