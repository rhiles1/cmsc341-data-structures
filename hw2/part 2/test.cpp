#include <iostream>
#include "BinaryTree.h"

int main() {
    BinaryTree tree(4);
    auto itr = tree.root();
    itr.insertLeft(4);
    itr = itr.left();
    itr.insertRight(5);
    tree.preorderDump();
}
