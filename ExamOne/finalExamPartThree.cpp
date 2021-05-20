#include <iostream>

using namespace std;

class Node {
public:
    Node() {
        left = nullptr;
        right = nullptr;
    }

    Node *left, *right;
    int data;
    int npl;


};

class BST {
public:
    friend Node;

    Node *root;

    Node *makeEmpty(Node *t) {
        if (t == NULL)
            return NULL;
        {
            makeEmpty(t->left);
            makeEmpty(t->right);
            delete t;
        }
        return NULL;
    }

    Node *insert(int x, Node *t) {
        if (t == NULL) {
            t = new Node;
            t->data = x;
            t->left = t->right = NULL;
        } else if (x < t->data)
            t->left = insert(x, t->left);
        else if (x > t->data)
            t->right = insert(x, t->right);
        return t;
    }

    Node *findMin(Node *t) {
        if (t == NULL)
            return NULL;
        else if (t->left == NULL)
            return t;
        else
            return findMin(t->left);
    }

    Node *findMax(Node *t) {
        if (t == NULL)
            return NULL;
        else if (t->right == NULL)
            return t;
        else
            return findMax(t->right);
    }

    Node *remove(int x, Node *t) {
        Node *temp;
        if (t == NULL)
            return NULL;
        else if (x < t->data)
            t->left = remove(x, t->left);
        else if (x > t->data)
            t->right = remove(x, t->right);
        else if (t->left && t->right) {
            temp = findMin(t->right);
            t->data = temp->data;
            t->right = remove(t->data, t->right);
        } else {
            temp = t;
            if (t->left == NULL)
                t = t->right;
            else if (t->right == NULL)
                t = t->left;
            delete temp;
        }

        return t;
    }

    void inorder(Node *t) {
        if (t == NULL)
            return;
        inorder(t->left);
        cout << t->data << " ";
        inorder(t->right);
    }

    Node *find(Node *t, int x) {
        if (t == NULL)
            return NULL;
        else if (x < t->data)
            return find(t->left, x);
        else if (x > t->data)
            return find(t->right, x);
        else
            return t;
    }

public:
    BST() {
        root = NULL;
    }

    ~BST() {
        root = makeEmpty(root);
    }

    void insert(int x) {
        root = insert(x, root);
    }

    void remove(int x) {
        root = remove(x, root);
    }

    void display() {
        inorder(root);
        cout << endl;
    }

    void search(int x) {
        root = find(root, x);
    }
};

void setNPLs(Node *node) {
    // I assumed setNPLs is a method of the Node class
    if (node == nullptr) { // null node case
        return;
    }

    if (node->left != nullptr && node->right != nullptr) { // two child case
        setNPLs(node->left);
        setNPLs(node->right);

        int nplLeft = node->left->npl;
        int nplRight = node->right->npl;

        if (nplLeft > nplRight) { // npl = min(children's npls) + 1
            node->npl = nplRight + 1;
        } else {
            node->npl = nplLeft + 1;
        }
    } else if (node->left != nullptr) { // left child case, npl = 0
        setNPLs(node->left);
        node->npl = 0;
    } else if (node->right != nullptr) { // right child case, npl = 0
        setNPLs(node->right);
        node->npl = 0;
    } else { // no child case, npl = 0
        node->npl = 0;
    }
}

int main() {
    BST testOne;
    testOne.insert(50);
    testOne.insert(10);
    testOne.insert(1);
    testOne.insert(27);
    testOne.insert(92);
    testOne.insert(46);
    testOne.insert(12);
    testOne.insert(100);
    testOne.insert(146);
    testOne.insert(90);
    testOne.insert(89);

    setNPLs(testOne.root);
    int i = 0;
}