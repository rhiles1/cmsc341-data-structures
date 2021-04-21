#include "utree.h"
#include "dtree.h"

#include <random>

#define NUMACCTS 20
#define RANDDISC (distAcct(rng))

std::mt19937 rng(10);
std::uniform_int_distribution<> distAcct(0, 9999);

class Tester {
public:
    bool testBasicDTreeInsert(DTree& dtree);

    bool testBasicUTreeInsert(UTree& utree);

    bool testBasicDTreeInsertDelete(DTree& dtree);

    };

bool Tester::testBasicDTreeInsert(DTree& dtree) {
    bool allInserted = true;
    for(int i = 0; i < NUMACCTS; i++) {
        int disc = RANDDISC;
        Account newAcct = Account("", disc, 0, "", "");
        if(!dtree.insert(newAcct)) {
            cout << "Insertion on node " << disc << " did not return true" << endl;
            allInserted = false;
        }
    }
    return allInserted;
}

bool Tester::testBasicDTreeInsertDelete(DTree& dtree) {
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
    Account testAccount12("test user", 12, false, "test badge", "test status");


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
    dtree.remove(11, dtree._root);
    dtree.insert(testAccount12);

    try {
        dtree.retrieve(11);
        return false;
    } catch (std::exception e) {
        return true;
    }
}

bool Tester::testBasicUTreeInsert(UTree& utree) {
    string dataFile = "accounts.csv";
    try {
        utree.loadData(dataFile);
    } catch(std::invalid_argument e) {
        std::cerr << e.what() << endl;
        return false;
    }
    return true;
}

int main() {
    { // basic insert
        Tester tester;

        /* Basic dtree tests */
        DTree dtree;

        cout << "Testing DTree insertion...";
        if (tester.testBasicDTreeInsert(dtree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }

        cout << "Resulting DTree:" << endl;
        dtree.dump();
        cout << endl;
    }
    { // basic remove
        Tester tester;

        /* Basic dtree tests */
        DTree dtree;

        cout << "Testing DTree insertion...";
        if (tester.testBasicDTreeInsert(dtree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }

        cout << "Resulting DTree:" << endl;
        dtree.dump();
        cout << endl;
    }
    { // assignment operator

    }
    {
        Tester tester;

        /* Basic UTree tests */
        UTree utree;

        cout << "\n\nTesting UTree insertion...";
        if(tester.testBasicUTreeInsert(utree)) {
            cout << "test passed" << endl;
        } else {
            cout << "test failed" << endl;
        }

        cout << "Resulting UTree:" << endl;
        utree.dump();
        cout << endl;

        return 0;
    }
}