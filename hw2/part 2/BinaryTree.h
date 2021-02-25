#ifndef TREE_BINARYTREE_H
#define TREE_BINARYTREE_H

class BinaryTree;

class Node {
public:
    Node(int data);
    void preorderDump();
    Node * m_left;
    Node * m_right;
private:
    int m_data;
};

Node::Node(int data) {
    m_data = data;
}

void Node::preorderDump() {
    std::cout << m_data << std::endl;
    if(m_left != nullptr)
        m_left->preorderDump();

    if(m_right != nullptr)
        m_right->preorderDump();
}

class BinaryTree {
public:
    BinaryTree(int rootData);
    class Iterator {
    public:
        Iterator(Node * node);
        bool operator!=(Iterator rhs);
        Iterator left();
        Iterator right();
        void insertLeft(int data);
        void insertRight(int data);
    private:
        // whatever you want to add
        Node * m_current;
    };

    Iterator root();
    // prints the tree as preorder traversal
    void preorderDump();

private:
    Node * m_root;
};

BinaryTree::Iterator::Iterator(Node *node) {
    m_current = node;
}

bool BinaryTree::Iterator::operator!=(BinaryTree::Iterator rhs) {
    return false;
}

BinaryTree::Iterator BinaryTree::Iterator::left() {
    m_current = m_current->m_left;
    Iterator returnIterator = *this;
    return returnIterator;
}

BinaryTree::Iterator BinaryTree::Iterator::right() {
    m_current = m_current->m_right;
    Iterator returnIterator = *this;
    return returnIterator;
}

void BinaryTree::Iterator::insertLeft(int data) {
    m_current->m_left = new Node(data);
}

void BinaryTree::Iterator::insertRight(int data) {
    m_current->m_right = new Node(data);
}

BinaryTree::BinaryTree(int rootData) {
    m_root = new Node(rootData);
}

BinaryTree::Iterator BinaryTree::root() {
    return Iterator(m_root);
}

void BinaryTree::preorderDump() {
    m_root->preorderDump();
}

#endif //TREE_BINARYTREE_H
