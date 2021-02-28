#include "bufferlist.h"
#include <assert.h>

class Tester {
public:
    bool BufferEnqueueDequeue(Buffer &buffer, int dataCount);

    bool BufferEnqueueFull(int size);

    bool BufferCopyConstructor(const Buffer &buffer);

    void BufListEnqueuePerformance(int numTrials, int N);
};

int main() {
    {
        try {
            Tester tester;
            int bufferSize = 10;
            Buffer buffer(bufferSize);
            for (int i = 0; i < 11; ++i) {
                buffer.enqueue(rand() % 100);
            }
            for (int i = 0; i < 10; ++i) {
                buffer.dump();
                buffer.dequeue();
            }
            buffer.dump();

        } catch (overflow_error e) {
            cout << e.what() << endl;
        } catch (exception e) {
            cout << e.what() << endl;
        }
    }


    { // buffer list tester
        BufferList test1(2);
        for (int i = 0; i < 21; ++i) {
            test1.enqueue(i);
        }
        test1.dump();
        try {
            for (int i = 0; i < 23; ++i) {
                cout << test1.dequeue() << endl;
            }
        } catch (exception e) {
            cout << e.what() << endl;
        }
    }
    { // buffer tester

        Buffer test1(5);

        test1.enqueue(1);
        test1.enqueue(6);
        test1.enqueue(4);
        test1.enqueue(2);
        test1.enqueue(1);

//        test1.enqueue(1);
        test1.dump();
        test1.dequeue();
        test1.dequeue();
    }
    {
        Tester tester;
        int bufferSize = 10;
        Buffer buffer(bufferSize);
        //testing insertion/removal for 1 data item
        cout << "\nTest case: Buffer class: Inserting/removing 1 data item:\n";
        if (tester.BufferEnqueueDequeue(buffer, 1))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Tester tester;
        int bufferSize = 10;
        Buffer buffer(bufferSize);
        //testing insertion/removal for half data size
        cout << "\nTest case: Buffer class: Inserting/removing half data size:\n";
        if (tester.BufferEnqueueDequeue(buffer, bufferSize / 2))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Tester tester;
        int bufferSize = 10;
        Buffer buffer(bufferSize);
        //testing insertion/removal for full data size
        cout << "\nTest case: Buffer class: Inserting/removing full data size:\n";
        if (tester.BufferEnqueueDequeue(buffer, bufferSize))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    try { // exception in here
        Tester tester;
        int bufferSize = 10;
        Buffer buffer(bufferSize);
        //testing insertion in a full buffer
        cout << "\nTest case: Buffer class: Throwing exception while inserting in full buffer:\n";
        if (tester.BufferEnqueueFull(1000))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    } catch (exception e) {
        cout << e.what() << endl;
    }
    {
        int i = 0;
    }
    try {
        Tester tester;
        // testing Buffer class copy constructor with buffer size less than zero
        cout << "\nTest case: Buffer class: Copy constructor, negative buffer size:\n";
        Buffer buffer(-10);
        if (tester.BufferCopyConstructor(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    } catch (exception e) {
        cout << e.what() << endl;
    }
//    {
//        Tester tester;
//        int bufferSize = 10;
//        Buffer buffer(bufferSize);
//        //Measuring the efficiency of insertion functionality
//        cout << "\nMeasuring the efficiency of insertion functionality:" << endl;
//        int M = 5;//number of trials
//        int N = 10000;//original input size
//        tester.BufListEnqueuePerformance(M, N);
//    }
//    {
//        Tester tester;
//        int bufferSize = 10;
//        Buffer buffer(bufferSize);
//        //an example of BufferList::dump()
//        cout << "\nHere is an example of a linked list:" << endl;
//        BufferList bufferList(5);
//        for (int i=40;i>0;i--)
//            bufferList.enqueue(i);
//        bufferList.dump();
//    }
    return 0;
}

bool Tester::BufferEnqueueFull(int size) {
    Buffer aBuffer(size);
    for (int i = 0; i < size; i++)
        aBuffer.enqueue(i);
    try {
        //trying to insert in a full buffer
        aBuffer.enqueue(size + 1);
    }
    catch (overflow_error &e) {
        //the exception that we expect
        return true;
    }
    catch (...) {
        //any other exception, this case is not acceptable
        return false;
    }
    //no exception thrown, this case is not acceptable
    return false;
}

bool Tester::BufferEnqueueDequeue(Buffer &buffer, int dataCount) {
    int testArray[dataCount];

    for (int i = 0; i < dataCount; ++i) {
        testArray[i] = rand() % 100;
        buffer.enqueue(testArray[i]);
    }
    for (int i = 0; i < dataCount; ++i) {
        assert(testArray[i] == buffer.dequeue()); //***
    }
    return true;
}

bool Tester::BufferCopyConstructor(const Buffer &buffer) {
    Buffer newBuffer(buffer);
    return true;
}

void Tester::BufListEnqueuePerformance(int numTrials, int N) {

}
