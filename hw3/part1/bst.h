#ifndef BST_BST_H
#define BST_BST_H
#include <exception>
using namespace std;

class BST;
class Test;

class Node {
public:
    Node(int mKey, int mValue) : m_key(mKey), m_value(mValue) {
        m_left = m_right = nullptr;
    }
    void insert(int key, int value);
    int get(int key);

private:
    friend BST;
    friend Test;
    int m_key;
    int m_value;
    Node * m_left;
    Node * m_right;
    Node * m_parent;
};

class BST {
public:
    BST(int rootKey, int rootValue);
    void insert(int key, int value);
    int get(int key);  // returns the value associated with key

    // this is for individual work!
    class SortedListIterator {
    public:
        SortedListIterator();
        SortedListIterator operator++(int ignoreMe);
        bool operator!=(SortedListIterator rhs);
        int operator*(); // returns the key that the iterator is pointing to
    private: // DO NOT ADD ANYTHING HERE
        friend BST;
        Node * m_current;
    };
    SortedListIterator begin();
    SortedListIterator end();

private:
    friend Test;
    Node * m_root;
};

BST::SortedListIterator::SortedListIterator() {
    m_current = nullptr;
}

BST::SortedListIterator BST::SortedListIterator::operator++(int ignoreMe) {
    if (m_current->m_right != nullptr){ // parent to right child
        if (m_current->m_right->m_left == nullptr){ // parent to right, no children
            m_current = m_current->m_right;
            return *this;
        }
        else { // parent to right, has children on left
            Node * returnNode = m_current->m_right->m_left;
            while (returnNode->m_left != nullptr){ // leftmost (smallest) child
                returnNode = returnNode->m_left;
            }
            m_current = returnNode;
            return *this;
        }
    }
    else if (m_current->m_parent != nullptr && m_current->m_parent->m_value > m_current->m_value) { // left child to parent, m_right is null & m_left has already been visited
        m_current = m_current->m_parent;
        return *this;
    } else { // right child to next parent greater than itself
        Node * returnNode = m_current->m_parent;
        while (returnNode->m_parent != nullptr && returnNode->m_value < m_current->m_value) { // first parent that is greater than current
            returnNode = returnNode->m_parent;
        }
        m_current = returnNode;
        return *this;
    }
}

bool BST::SortedListIterator::operator!=(BST::SortedListIterator rhs) {
    return m_current != rhs.m_current;
}

int BST::SortedListIterator::operator*() {
    return m_current->m_value;
}

BST::SortedListIterator BST::begin() {
    SortedListIterator returnItr;
    Node * currNode = m_root;
    while (currNode->m_left != nullptr){
        currNode = currNode->m_left;
    }
    returnItr.m_current = currNode;
    return returnItr;
}

BST::SortedListIterator BST::end() {
    SortedListIterator returnItr;
    Node * currNode = m_root;
    while (currNode->m_right != nullptr){
        currNode = currNode->m_right;
    }
    returnItr.m_current = currNode;
    return returnItr;
}

void Node::insert(int key, int value) {
    if (key == m_key){
        m_value = value; // updates
        // or throw exception();
    } else if (key > m_key){
        // insert on right
        if (m_right == nullptr){
            m_right = new Node(key, value);
            m_right->m_parent = this;
        } else {
            m_right->insert(key, value);
        }
    } else {
        // insert of the left
        if (m_left == nullptr){
            m_left = new Node(key, value);
            m_left->m_parent = this;
        } else {
            m_left->insert(key, value);
        }
    }
}

int Node::get(int key) {
    if (key == m_key){
        return m_value;
    } else if (key > m_key){
        // insert on right
        if (m_right == nullptr){
            throw runtime_error("Node not found!");
        } else {
            m_right->get(key);
        }
    } else {
        // insert of the left
        if (m_left == nullptr){
            throw runtime_error("Node not found!");
        } else {
            m_left->get(key);
        }
    }
}

BST::BST(int rootKey, int rootValue) {
    m_root = new Node(rootKey, rootValue);
    m_root->m_parent = nullptr;
}

void BST::insert(int key, int value) {
    m_root->insert(key, value);
}

int BST::get(int key) {
    return m_root->get(key);
}

#endif //BST_BST_H