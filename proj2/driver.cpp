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
    {
        DTree dtree;
        Account testAccount1("test user", 10, false, "test badge", "test satatus");
        Account testAccount2("test user", 5, false, "test badge", "test satatus");
        Account testAccount3("test user", 15, false, "test badge", "test satatus");
        Account testAccount4("test user", 8, false, "test badge", "test satatus");
        Account testAccount5("test user", 12, false, "test badge", "test satatus");

        dtree.insert(testAccount1);
        dtree.insert(testAccount2);
        dtree.insert(testAccount3);
        dtree.insert(testAccount4);
        dtree.insert(testAccount5);


        int i = 0;
    }


//    Tester tester;
//
//    /* Basic dtree tests */
//    DTree dtree;
//
//    cout << "Testing DTree insertion...";
//    if(tester.testBasicDTreeInsert(dtree)) {
//        cout << "test passed" << endl;
//    } else {
//        cout << "test failed" << endl;
//    }
//
//    cout << "Resulting DTree:" << endl;
//    dtree.dump();
//    cout << endl;
//
//    /* Basic UTree tests */
//    UTree utree;
//
//    cout << "\n\nTesting UTree insertion...";
//    if(tester.testBasicUTreeInsert(utree)) {
//        cout << "test passed" << endl;
//    } else {
//        cout << "test failed" << endl;
//    }
//
//    cout << "Resulting UTree:" << endl;
//    utree.dump();
//    cout << endl;
//
//    return 0;
}