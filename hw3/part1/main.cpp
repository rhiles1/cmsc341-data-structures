#include <iostream>
#include <cassert>
#include "bst.h"

using namespace std;

class Test {
public:
    void testInsertGet();
    void testExceptionThrown();
    void testIterator();
};

void assertTrue(bool statement, string message) {
    if (statement) {
        cout << "Passed! " << endl;
    } else {
        cout << "Failed! " << message << endl;
    }
}


void Test::testInsertGet() {
    BST TreeOne = BST(1, 5);
    TreeOne.insert(3, 7);
    TreeOne.insert(10, 14);

    assertTrue(TreeOne.m_root->m_value == 5, "Root is correct value");
    assertTrue(TreeOne.m_root->m_key == 1, "Root key is correct value");
    assertTrue(TreeOne.get(1) == 5, "insert test 1");
    assertTrue(TreeOne.get(3) == 7, "insert test 2");
    assertTrue(TreeOne.get(10) == 14, "insert test 3");
}

void Test::testExceptionThrown() {
    try {
        BST TreeOne = BST (3, 3);
        TreeOne.get(5);
    } catch (exception ex) {
        cout << "Passed (exception thrown) " << endl;
    }
}

void Test::testIterator() {
    BST list = BST(500, 500);
    srand (time(NULL));
    for (int i = 0; i < 10; ++i) {
        int randoNumero = rand()%1000;
        list.insert(randoNumero, randoNumero);
        cout << "Inserting: " << randoNumero << endl;
    }
//    list.insert(10, 10);
//    list.insert(0, 0);
//    list.insert(54, 54);
//    list.insert(29, 29);
//    list.insert(28, 28);
//    list.insert(63, 63);
//    list.insert(40, 40);
//    list.insert(32, 32);
//    list.insert(53, 53);
//    list.insert(46, 46);
//    list.insert(65, 65);
//    list.insert(62, 62);
//    list.insert(67, 67);
//    list.insert(66, 66);

    // TODO: Why won't it output last one??
    int counter = 0;
    for(auto itr = list.begin(); itr != list.end(); itr++){
        cout << *itr << endl;
    }
}

int main() {
    Test t;
    t.testInsertGet();
    t.testExceptionThrown();
    t.testIterator();
}