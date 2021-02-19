#include <iostream>
#include <cassert>
#include "linkedList.h"
using namespace std;

int main() {
    { // Collaboration #1
        try{
            cout << endl << "Testing append() / get()!!!" << endl;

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
    { // Individual # 2
        try{
            cout << endl << "Testing insert() / remove()!!!" << endl;

            LinkedList test1;
            test1.insert(45, 0);
            test1.insert(1423, 1);
            test1.insert(234, 2);
            test1.insert(69, 2);
            test1.insert(4, 3);
            test1.insert(5, 5);

            // Test 1
            if (test1.get(0) == 45) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(0) == 45);

            // Test 2
            if (test1.get(4) == 234) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(4) == 234);

            // Test 3
            if (test1.get(2) == 69) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(2) == 69);

            test1.remove(0);
            test1.remove(4);
            test1.remove(2);

            // Test 1
            if (test1.get(0) == 1423) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(0) == 1423);

            // Test 2
            if (test1.get(1) == 69) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(1) == 69);

            // Test 3
            if (test1.get(2) == 234) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(2) == 234);
        }catch(exception ex){
            cout << ex.what() << endl;
        }
    }
    { // this is just to test reverse
        try{
            cout << endl << "Testing reverse()!!!" << endl;

            LinkedList test1;
            test1.append(123);
            test1.append(83);
            test1.append(7);
            test1.append(3);
            test1.append(5);
            test1.append(1);
            test1.append(533);

            test1.reverse();

            // Test 1
            if (test1.get(6) == 123) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(6) == 123);

            // Test 2
            if (test1.get(3) == 3) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(3) == 3);

            // Test 3
            if (test1.get(0) == 533) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(0) == 533);

            test1.reverse();

            // Test 4
            if (test1.get(0) == 123) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(0) == 123);

            // Test 5
            if (test1.get(3) == 3) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(3) == 3);

            // Test 6
            if (test1.get(6) == 533) cout << "test passed!" << endl;
            else cout << "test failed!" << endl;
            assert(test1.get(6) == 533);
        }catch(exception ex){
            cout << ex.what() << endl;
        }
    }
    { // Testing get() exception
        try{
            cout << endl << "Testing get() exception!!!" << endl;

            LinkedList test1;
            test1.append(1);
            test1.append(2);
            test1.append(3);

            test1.get(0);
            test1.get(1);
            test1.get(2);
            test1.get(3); // exception thrown here

            cout << "test failed!" << endl;
        }catch(exception ex){
            cout << ex.what() << endl;
            cout << "test passed!" << endl;
        }
    }
    { // Testing insert() exception
        try{
            cout << endl << "Testing insert() exception!!!" << endl;

            LinkedList test1;
            test1.insert(836, 0);
            test1.insert(629, 0);
            test1.insert(374, 2);
            test1.insert(835, 4); // exception thrown here

            cout << "test failed!" << endl;
        }catch(exception ex){
            cout << ex.what() << endl;
            cout << "test passed!" << endl;
        }
    }
    { // Testing remove() exception
        try{
            cout << endl << "Testing insert() exception!!!" << endl;

            LinkedList test1;
            test1.insert(836, 0);
            test1.insert(629, 0);
            test1.insert(374, 2);
            test1.insert(835, 3);

            test1.remove(3);
            test1.remove(0);
            test1.remove(1);
            test1.remove(0);
            test1.remove(0); // exception thrown here

            cout << "test failed!" << endl;
        }catch(exception ex){
            cout << ex.what() << endl;
            cout << "test passed!" << endl;
        }
    }
    { // #7.a
//        int * ptrOg = (int *) 0x55555556cf40;
//        *ptrOg = 55;
//        int j = 0;
//        int * ptr = (int *) 0x55555556cf40;
//        *ptr = 0;
//        int i = 0;
    }
    { // #7.b
//        int capacity = 5;
//        int * data = new int[5];
//        for (int i = 0; i < capacity; i++) {
//            data[i] = i;
//        }
//
//        int * tmp = new int[2 * capacity];
//        for (int i = 0; i < capacity; i++) {
//            tmp[i] = data[i] ;
//        }
//        data = tmp;
//        capacity = 2 * capacity;
//
//        delete [] tmp;
//        delete [] data;
    }

    return 0;
}