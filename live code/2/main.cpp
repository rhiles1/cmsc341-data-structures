#include <iostream>
#include <cassert>
#include "linkedList.h"
using namespace std;

int main() {
    { // Collaboration #1
        try{
            LinkedList test1;
            test1.append(31);
            test1.append(4324);
            test1.append(3);

            // Test 1
            if (test1.get(0) == 31) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(0) == 31);

            // Test 2
            if (test1.get(1) == 4324) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(1) == 4324);

            // Test 3
            if (test1.get(2) == 3) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(2) == 3);
        }
        catch(exception ex){
            cout << ex.what() << endl;
        }
    }
    { // Collaborative # 2
        try{
            LinkedList test1;
            test1.insert(45, 0);
            test1.insert(1423, 1);
            test1.insert(234, 2);
            test1.insert(69, 2);
            test1.insert(4, 3);
            test1.insert(5, 5);

            for (int i = 0; i < 5; ++i) {
                cout << test1.get(i) << endl;
            }

            test1.remove(0);
            test1.remove(4);
            test1.remove(2);
            test1.remove(2);
            int i = 0;
        }catch(exception ex){
            cout << ex.what() << endl;
        }
    }
    {
        LinkedList test1;
        test1.append(1);
        test1.append(2);
        test1.append(3);
        test1.append(4);
        test1.append(5);
        test1.reverse();
        int i = 0;
    }


//    45
//    1423
//    69
//    4
//    234


    return 0;
}


// uses unnamed namepsaces for testing
// consult testing webpage as well
