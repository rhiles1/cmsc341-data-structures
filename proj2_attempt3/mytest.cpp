#include "utree.h"
#include "dtree.h"

#include <random>

#define NUMACCTS 20
#define RANDDISC (distAcct(rng))

std::mt19937 rng(10);
std::uniform_int_distribution<> distAcct(0, 9999);

class Tester {
public:
    bool testBasicDTreeInsert(DTree &dtree);

    bool testBasicUTreeInsert(UTree &utree);

    bool testBasicDTreeInsertDelete(DTree &dtree);

    bool testBasicDTreeInsertDeleteInsert(DTree &dtree);

    bool testComplexDTreeInsertDeleteInsert(DTree &dtree);

    bool testBasicDTreeAssignmentOperator(DTree &dtree);

    bool testBasicUTreeRemove(UTree &utree);

    bool testComplexUTreeInsert(UTree &utree);

    bool testUTreeHeight(UTree &utree, UNode *currNode);
};

bool Tester::testBasicDTreeInsert(DTree &dtree) {
    bool allInserted = true;
    for (int i = 0; i < NUMACCTS; i++) {
        int disc = RANDDISC;
        Account newAcct = Account("", disc, 0, "", "");
        if (!dtree.insert(newAcct)) {
            cout << "Insertion on node " << disc << " did not return true" << endl;
            allInserted = false;
        }
    }
    return allInserted;
}

bool Tester::testBasicDTreeInsertDelete(DTree &dtree) {
    Account testAccount1("test user", 7, false, "test badge", "test status");
    Account testAccount2("test user", 4, false, "test badge", "test status");
    Account testAccount3("test user", 3, false, "test badge", "test status");
    Account testAccount4("test user", 6, false, "test badge", "test status");
    Account testAccount5("test user", 5, false, "test badge", "test status");
    Account testAccount6("test user", 14, false, "test badge", "test status");
    Account testAccount7("test user", 15, false, "test badge", "test status");
    Account testAccount8("test user", 8, false, "test badge", "test status");
    Account testAccount9("test user", 13, false, "test badge", "test status");
    Account testAccount10("test user", 9, false, "test badge", "test status");
    Account testAccount11("test user", 11, false, "test badge", "test status");
    Account testAccount12("test user", 17, false, "test badge", "test status");


    dtree.insert(testAccount1);
    dtree.insert(testAccount2);
    dtree.insert(testAccount3);
    dtree.insert(testAccount4);
    dtree.insert(testAccount5);
    dtree.insert(testAccount6);
    dtree.remove(14, dtree._root);
    dtree.insert(testAccount7);
    dtree.insert(testAccount8);
    dtree.insert(testAccount9);
    dtree.insert(testAccount10);
    dtree.insert(testAccount11);
    dtree.insert(testAccount12);

    return true;
}

bool Tester::testBasicDTreeInsertDeleteInsert(DTree &dtree) {
    Account testAccount1("test user", 7, false, "test badge", "test status");
    Account testAccount2("test user", 4, false, "test badge", "test status");
    Account testAccount3("test user", 3, false, "test badge", "test status");
    Account testAccount4("test user", 6, false, "test badge", "test status");
    Account testAccount5("test user", 5, false, "test badge", "test status");
    Account testAccount6("test user", 14, false, "test badge", "test status");
    Account testAccount7("test user", 15, false, "test badge", "test status");
    Account testAccount8("test user", 8, false, "test badge", "test status");
    Account testAccount9("test user", 13, false, "test badge", "test status");
    Account testAccount10("test user", 9, false, "test badge", "test status");
    Account testAccount11("test user", 11, false, "test badge", "test status");
    Account testAccount12("test user", 17, false, "test badge", "test status");


    dtree.insert(testAccount1);
    dtree.insert(testAccount2);
    dtree.insert(testAccount3);
    dtree.insert(testAccount4);
    dtree.insert(testAccount5);
    dtree.insert(testAccount6);
    dtree.remove(14, dtree._root);
    dtree.insert(testAccount7);
    dtree.insert(testAccount8);
    dtree.insert(testAccount9);
    dtree.insert(testAccount10);
    dtree.insert(testAccount11);
    dtree.insert(testAccount12);

    return true;
}

bool Tester::testComplexDTreeInsertDeleteInsert(DTree &dtree) {
    Account testAccount1("test user", 7, false, "test badge", "test status");
    Account testAccount2("test user", 4, false, "test badge", "test status");
    Account testAccount3("test user", 3, false, "test badge", "test status");
    Account testAccount4("test user", 6, false, "test badge", "test status");
    Account testAccount5("test user", 5, false, "test badge", "test status");
    Account testAccount6("test user", 14, false, "test badge", "test status");
    Account testAccount7("test user", 15, false, "test badge", "test status");
    Account testAccount8("test user", 8, false, "test badge", "test status");
    Account testAccount9("test user", 13, false, "test badge", "test status");
    Account testAccount10("test user", 9, false, "test badge", "test status");
    Account testAccount11("test user", 11, false, "test badge", "test status");
    Account testAccount12("test user", 17, false, "test badge", "test status");
    Account testAccount13("test user", 30, false, "test badge", "test status");
    Account testAccount14("test user", 21, false, "test badge", "test status");
    Account testAccount15("test user", 30, false, "test badge", "test status");
    Account testAccount16("test user", 25, false, "test badge", "test status");
    Account testAccount17("test user", 23, false, "test badge", "test status");
    Account testAccount18("test user", 22, false, "test badge", "test status");
    Account testAccount19("test user", 24, false, "test badge", "test status");
    Account testAccount20("test user", 26, false, "test badge", "test status");
    Account testAccount21("test user", 28, false, "test badge", "test status");
    Account testAccount22("test user", 27, false, "test badge", "test status");
    Account testAccount23("test user", 29, false, "test badge", "test status");


    dtree.insert(testAccount1);
    dtree.insert(testAccount2);
    dtree.insert(testAccount3);
    dtree.insert(testAccount4);
    dtree.insert(testAccount5);
    dtree.insert(testAccount6);
    dtree.remove(14, dtree._root);
    dtree.insert(testAccount7);
    dtree.insert(testAccount8);
    dtree.insert(testAccount9);
    dtree.insert(testAccount10);
    dtree.insert(testAccount11);
    dtree.insert(testAccount12);
    dtree.insert(testAccount13);
    dtree.remove(17, dtree._root);
    dtree.remove(11, dtree._root);
    dtree.insert(testAccount14);
    dtree.insert(testAccount15);
    dtree.insert(testAccount16);
    dtree.insert(testAccount17);
    dtree.insert(testAccount18);
    dtree.insert(testAccount19);
    dtree.insert(testAccount20);
    dtree.insert(testAccount21);
    dtree.insert(testAccount22);
    dtree.insert(testAccount23);
    dtree.remove(30, dtree._root);

    return true;
}

bool Tester::testBasicUTreeInsert(UTree &utree) {
    string dataFile = "accounts.csv";
    try {
        utree.loadData(dataFile);
    } catch (std::invalid_argument e) {
        std::cerr << e.what() << endl;
        return false;
    }
    return true;
}

bool Tester::testBasicDTreeAssignmentOperator(DTree &dtree) {
    Account testAccount1("test user", 7, false, "test badge", "test status");
    Account testAccount2("test user", 4, false, "test badge", "test status");
    Account testAccount3("test user", 3, false, "test badge", "test status");
    Account testAccount4("test user", 6, false, "test badge", "test status");
    Account testAccount5("test user", 5, false, "test badge", "test status");
    Account testAccount6("test user", 14, false, "test badge", "test status");
    Account testAccount7("test user", 15, false, "test badge", "test status");
    Account testAccount8("test user", 8, false, "test badge", "test status");
    Account testAccount9("test user", 13, false, "test badge", "test status");
    Account testAccount10("test user", 9, false, "test badge", "test status");
    Account testAccount11("test user", 11, false, "test badge", "test status");
    Account testAccount12("test user", 17, false, "test badge", "test status");


    dtree.insert(testAccount1);
    dtree.insert(testAccount2);
    dtree.insert(testAccount3);
    dtree.insert(testAccount4);
    dtree.insert(testAccount5);
    dtree.insert(testAccount6);
    dtree.insert(testAccount7);
    dtree.insert(testAccount8);
    dtree.insert(testAccount9);
    dtree.insert(testAccount10);
    dtree.insert(testAccount11);
    dtree.insert(testAccount12);

    DTree dtree2;
    dtree2.insert(testAccount1);
    dtree2.insert(testAccount1);

    dtree2 = dtree;
    return true;
}

bool Tester::testBasicUTreeRemove(UTree &utree) {
    string dataFile = "accounts.csv";
    try {
        utree.loadData(dataFile);
    } catch (std::invalid_argument e) {
        std::cerr << e.what() << endl;
        return false;
    }
    DNode *userToRemove = utree.retrieveUser("Cinnamon", 5796);
    utree.removeUser("Cinnamon", 5796, userToRemove);

    return true;
}

bool Tester::testComplexUTreeInsert(UTree &utree) {
    string dataFile = "accounts.csv";
    try {
        utree.loadData(dataFile);
    } catch (std::invalid_argument e) {
        std::cerr << e.what() << endl;
        return false;
    }

    return true;
}

bool Tester::testUTreeHeight(UTree &utree, UNode *currNode) {
    return true;
}

int main() {
    Tester tester;
    { // basic insert
        DTree dtree;
        cout << "Testing DTree insert...";
        if (tester.testBasicDTreeInsert(dtree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }
    }
    { // basic insert-delete
        DTree dtree;
        cout << "Testing DTree insert-delete...";
        if (tester.testBasicDTreeInsertDelete(dtree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }
    }
    { // basic insert-delete-insert into spot
        DTree dtree;
        cout << "Testing DTree insert-delete-insert...";
        if (tester.testBasicDTreeInsertDeleteInsert(dtree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }
    }
    { // complex insert-delete-insert into spot
        DTree dtree;
        cout << "Testing complex DTree insert-delete-insert...";
        if (tester.testComplexDTreeInsertDeleteInsert(dtree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }
    }
    { // assignment operator
        DTree dtree;
        cout << "Testing complex DTree insert-delete-insert...";
        if (tester.testBasicDTreeAssignmentOperator(dtree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }
    }
    {
        UTree utree;

        cout << "\n\nTesting UTree insertion...";
        if (tester.testBasicUTreeInsert(utree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }

        cout << "Resulting UTree:" << endl;
        utree.dump();
        cout << endl;
    }
    { // basic remove
        UTree utree;

        cout << "\n\nTesting UTree insertion...";
        if (tester.testBasicUTreeRemove(utree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }

        cout << "Resulting UTree:" << endl;
        utree.dump();
        cout << endl;
    }
    { // check complex UTree insert
        UTree utree;

        cout << "\n\nTesting UTree insertion...";
        if (tester.testComplexUTreeInsert(utree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }

        cout << "Resulting UTree:" << endl;
        utree.dump();
        cout << endl;
    }
}