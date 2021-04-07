#include <iostream>

using namespace std;

class BST;

class Test;

class Node {
public:
    Node(int mKey, int mValue) : m_key(mKey), m_value(mValue) {
        m_left = m_right = nullptr;
    }

    void insert(int keyToInsert, int valueToInsert);

private:
    friend BST;
    friend Test;
    Node *m_left, *m_right, *m_parent;
    int m_key;
    int m_value; // some data associating with the key

    Node *aunt();
};


class BST {
public:
    BST(int rootKey, int rootValue);

    void insert(int key, int value);

private:
    friend Test;
    Node *m_root;
};

#include<stdexcept>

using namespace std;

void Node::insert(int keyToInsert, int valueToInsert) {
    if (m_key < keyToInsert) {
        // "go to right"
        if (m_right) {
            m_right->insert(keyToInsert, valueToInsert);
        } else {
            m_right = new Node(keyToInsert, valueToInsert);
            m_right->m_parent = this;
        }
    } else {
        if (m_left) {
            m_left->insert(keyToInsert, valueToInsert);
        } else {
            m_left = new Node(keyToInsert, valueToInsert);
            m_left->m_parent = this;
        }
    }
}


BST::BST(int rootKey, int rootValue) {
    m_root = new Node(rootKey, rootValue);
}

void BST::insert(int key, int value) {
    m_root->insert(key, value);
}

class Test {
public:
    void test();
};

void assertTrue(bool statement, string message) {
    if (statement) {
        cout << "Passed!  " << message << endl;
    } else {
        cout << "Failed!  " << message << endl;
    }
}

void Test::test() {
//    Prints
//    Passed!  Root has correct key
//    Passed!  Root has correct value
//    Passed!  70 inserted to the right
//    Passed!  Aunt works
    BST sapling = BST(68, 421);  //laugh riot

    assertTrue(sapling.m_root->m_key == 68, "Root has correct key");
    assertTrue(sapling.m_root->m_value == 421, "Root has correct value");

    sapling.insert(70, 419);
    assertTrue(sapling.m_root->m_right->m_key == 70, "70 inserted to the right");
    sapling.insert(77, 1);
    sapling.insert(22, 2);
    assertTrue(sapling.m_root->m_right->m_right->aunt() == sapling.m_root->m_left, "Aunt works");
}


int main() {
    Test t;
    t.test();
}

Node *Node::aunt() {
    if (m_parent != nullptr) {
        if (m_parent->m_parent != nullptr) {
            if (m_parent->m_parent->m_key < m_parent->m_key) { // right subtree case
                return m_parent->m_parent->m_left;
            } else { // left subtree case
                return m_parent->m_parent->m_right;
            }
        } else {
            throw out_of_range("grand parent DNE!");
        }
    } else {
        throw out_of_range("parent DNE!");
    }
}