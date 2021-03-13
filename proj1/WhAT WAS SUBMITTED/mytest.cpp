// compiled on GL using: g++ -Wall -o mytest mytest.o bufferlist.cpp buffer.cpp
#include "bufferlist.h"
#include <assert.h>
using namespace std;

class Tester {
public:
    bool BufferEnqueueDequeue(Buffer &buffer, int dataCount);
    bool BufferEnqueueFull(int size);
    void BufferCopyConstructorHelper(Buffer &oldBuffer, int dataCount);
    static bool BufferCopyConstructor(const Buffer &buffer);
    void BufListEnqueuePerformance(int numTrials, int N);
    bool BufferEnqueueException(Buffer &buffer, int dataCount);
    bool BufferDequeueException(Buffer &buffer, int dataCount);
    static bool BufferAssignmentOperator(const Buffer &buffer);
    bool BufferListEnqueueDequeue(BufferList &bufferList, int dataCount);
    bool BufferListDequeueException(BufferList &bufferlist, int dataCount);
    static bool BufferListCopyConstructor(const BufferList &bufferList);
    void BufferListCopyConstructorHelper(BufferList &oldBuffer, int dataCount);
    bool BufferListAssignmentOperator(const BufferList &bufferList);

};

int main() {
    Tester tester;
    int bufferSize = 1000;
    {
        Buffer buffer(bufferSize);
        //testing insertion/removal for 1 data item
        cout << "\nTest case: Buffer class: Inserting/removing 1 data item:\n";
        if (tester.BufferEnqueueDequeue(buffer, 1))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        //testing insertion/removal for half data size
        cout << "\nTest case: Buffer class: Inserting/removing half data size:\n";
        if (tester.BufferEnqueueDequeue(buffer, bufferSize / 2))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        //testing insertion/removal for full data size
        cout << "\nTest case: Buffer class: Inserting/removing full data size:\n";
        if (tester.BufferEnqueueDequeue(buffer, bufferSize))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        //testing insertion in a full buffer
        cout << "\nTest case: Buffer class: Throwing exception while inserting in full buffer:\n";
        if (tester.BufferEnqueueFull(1000))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        //testing Buffer class copy constructor with buffer size less than zero
        cout << "\nTest case: Buffer class: Copy constructor, negative buffer size:\n";
        Buffer buffer(-10);
        if (tester.BufferCopyConstructor(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(0);
        tester.BufferCopyConstructorHelper(buffer, 0);
        //testing Buffer class copy constructor with buffer size = 0
        cout << "\nTest case: Buffer class: Copy constructor, buffer size = 0:\n";
        if (tester.BufferCopyConstructor(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        //testing Buffer class copy constructor with empty buffer
        cout << "\nTest case: Buffer class: Copy constructor, empty buffer:\n";
        if (tester.BufferCopyConstructor(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        tester.BufferCopyConstructorHelper(buffer, bufferSize / 2);
        //testing Buffer class copy constructor with half-full buffer
        cout << "\nTest case: Buffer class: Copy constructor, half-full buffer:\n";
        if (tester.BufferCopyConstructor(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        tester.BufferCopyConstructorHelper(buffer, bufferSize);
        //testing Buffer class copy constructor with full buffer
        cout << "\nTest case: Buffer class: Copy constructor, full buffer:\n";
        if (tester.BufferCopyConstructor(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        // testing buffer class for enqueue exception
        cout << "\nTest case: Buffer class: Enqueue, attempting to enqueue too many items:\n";
        if (tester.BufferEnqueueException(buffer, bufferSize))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        // testing buffer class for enqueue exception
        cout << "\nTest case: Buffer class: Dequeue, attempting to dequeue too many items:\n";
        if (tester.BufferDequeueException(buffer, bufferSize))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        //testing Buffer class assignment operator with buffer size less than zero
        cout << "\nTest case: Buffer class: Assignment operator, negative buffer size:\n";
        Buffer buffer(-10);
        if (tester.BufferAssignmentOperator(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(0);
        tester.BufferCopyConstructorHelper(buffer, 0);
        //testing Buffer class assignment operator with buffer size = 0
        cout << "\nTest case: Buffer class: Assignment operator, buffer size = 0:\n";
        if (tester.BufferAssignmentOperator(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        //testing Buffer class assignment operator with empty buffer
        cout << "\nTest case: Buffer class: Assignment operator, empty buffer:\n";
        if (tester.BufferAssignmentOperator(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        tester.BufferCopyConstructorHelper(buffer, bufferSize / 2);
        //testing Buffer class assignment operator with half-full buffer
        cout << "\nTest case: Buffer class: Assignment operator, half-full buffer:\n";
        if (tester.BufferAssignmentOperator(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        tester.BufferCopyConstructorHelper(buffer, bufferSize);
        //testing Buffer class assignment operator with full buffer
        cout << "\nTest case: Buffer class: Assignment operator, full buffer:\n";
        if (tester.BufferAssignmentOperator(buffer))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(5);
        // testing insertion/removal for 1 data item
        cout << "\nTest case: BufferList class: Inserting/removing 1 data item:\n";
        if (tester.BufferListEnqueueDequeue(bufferList, 1))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(5);
        // testing insertion/removal for half data size
        cout << "\nTest case: BufferList class: Inserting/removing data size for smallest buffer + 1:\n";
        if (tester.BufferListEnqueueDequeue(bufferList, 6))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(5);
        // testing insertion/removal for half data size
        cout << "\nTest case: BufferList class: Inserting/removing data size 10,000:\n";
        if (tester.BufferListEnqueueDequeue(bufferList, 10000))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(5);
        // testing removal of on empty list
        cout << "\nTest case: BufferList class: removing from an empty list:\n";
        if (tester.BufferListDequeueException(bufferList, 10000))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        Buffer buffer(bufferSize);
        //Measuring the efficiency of insertion functionality
        cout << "\nMeasuring the efficiency of insertion functionality:" << endl;
        int M = 5;//number of trials
        int N = 10000;//original input size
        tester.BufListEnqueuePerformance(M, N);
    }
    {
        //an example of BufferList::dump()
        cout << "\nHere is an example of a linked list:" << endl;
        BufferList bufferList(5);
        for (int i = 40; i > 0; i--)
            bufferList.enqueue(i);
        bufferList.dump();
    }
    {
        BufferList bufferList(100);
        tester.BufferListCopyConstructorHelper(bufferList, 500);
        //testing BufferList class copy constructor with full buffer
        cout << "\nTest case: Buffer class: copy constructor, full buffer:\n";
        if (tester.BufferListCopyConstructor(bufferList))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(100);
        tester.BufferListCopyConstructorHelper(bufferList, 0);
        //testing BufferList class copy constructor with empty buffer
        cout << "\nTest case: Buffer class: copy constructor, empty buffer:\n";
        if (tester.BufferListCopyConstructor(bufferList))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(0);
        tester.BufferListCopyConstructorHelper(bufferList, 0);
        //testing BufferList class copy constructor with empty buffer
        cout << "\nTest case: Buffer class: copy constructor, buffer size = 0:\n";
        if (tester.BufferListCopyConstructor(bufferList))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(100);
        tester.BufferListCopyConstructorHelper(bufferList, 500);
        //testing BufferList class assignment operator with full buffer
        cout << "\nTest case: Buffer class: assignment operator, full buffer:\n";
        if (tester.BufferListAssignmentOperator(bufferList))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(100);
        tester.BufferListCopyConstructorHelper(bufferList, 0);
        //testing BufferList class assignment operator with empty buffer
        cout << "\nTest case: Buffer class: assignment operator, empty buffer:\n";
        if (tester.BufferListAssignmentOperator(bufferList))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
    {
        BufferList bufferList(0);
        tester.BufferListCopyConstructorHelper(bufferList, 0);
        //testing BufferList class assignment operator with empty buffer
        cout << "\nTest case: Buffer class: assignment operator, buffer size = 0:\n";
        if (tester.BufferListAssignmentOperator(bufferList))
            cout << "\tTest passed!\n";
        else
            cout << "\tTest failed!\n";
    }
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

void Tester::BufferCopyConstructorHelper(Buffer &oldBuffer, int dataCount) {
    if (dataCount > 0) {
        for (int i = 0; i < dataCount; ++i) {
            oldBuffer.enqueue(rand() % 100);
        }
    }
}

bool Tester::BufferCopyConstructor(const Buffer &oldBuffer) {
    Buffer newBuffer(oldBuffer);
    // case that both are empty
    if (oldBuffer.m_capacity == 0 && newBuffer.m_capacity == 0) return true;
        // the case that sizes are the same and the table pointers are not the same
    else if (oldBuffer.m_count == newBuffer.m_count && oldBuffer.m_buffer != newBuffer.m_buffer) {
        for (int i = 0; i < oldBuffer.m_count; i++) {
            if ((oldBuffer.m_buffer[i] != newBuffer.m_buffer[i])) {
                return false;
            }
        }
        // clear new and check that data is still in old
        int dataArray[newBuffer.m_count];
        for (int i = 0; i < newBuffer.m_count; i++) {
            dataArray[i] = newBuffer.dequeue();
            assert(dataArray[i] == oldBuffer.m_buffer[i]);
        }
        return true;
    } else return false; // everything else
}

void Tester::BufListEnqueuePerformance(int numTrials, int N) {
    const int a = 2;
    double T = 0.0;
    clock_t start, stop;
    for (int k = 0; k < numTrials - 1; k++) {
        BufferList bufferListOne(100);
        start = clock();
        for (int i = 0; i < N; ++i) {
            bufferListOne.enqueue(rand() % 100);
        }
        stop = clock();
        T = stop - start;
        cout << "Inserting " << N * N << " members took " << T << " clock ticks (" << T / CLOCKS_PER_SEC << " seconds)!"
             << endl;
        N = N * a;
    }
}

bool Tester::BufferEnqueueException(Buffer &buffer, int dataCount) {
    try {
        Tester tester;
        Buffer buffer(dataCount);
        for (int i = 0; i < dataCount + 1; ++i) {
            buffer.enqueue(rand() % 100);
        }
    } catch (overflow_error e) {
        cout << e.what() << endl;
        return true;
    } catch (exception e) {
        cout << e.what() << endl;
    }
    return false;
}

bool Tester::BufferDequeueException(Buffer &buffer, int dataCount) {
    try {
        Tester tester;
        Buffer buffer(dataCount);
        for (int i = 0; i < dataCount; ++i) {
            buffer.enqueue(rand() % 100);
        }
        for (int i = 0; i < dataCount + 1; ++i) {
            buffer.dequeue();
        }
    } catch (overflow_error e) {
        cout << e.what() << endl;
        return true;
    } catch (exception e) {
        cout << e.what() << endl;
    }
    return false;
}

bool Tester::BufferAssignmentOperator(const Buffer &oldBuffer) {
    Buffer newBuffer = Buffer(0);
    newBuffer = oldBuffer;
    // case that both are empty
    if (oldBuffer.m_capacity == 0 && newBuffer.m_capacity == 0) return true;
        // the case that sizes are the same and the table pointers are not the same
    else if (oldBuffer.m_count == newBuffer.m_count && oldBuffer.m_buffer != newBuffer.m_buffer) {
        for (int i = 0; i < oldBuffer.m_count; i++) {
            if ((oldBuffer.m_buffer[i] != newBuffer.m_buffer[i])) {
                return false;
            }
        }
        // clear lhs and check that data is still in rhs
        int dataArray[newBuffer.m_count];
        for (int i = 0; i < newBuffer.m_count; i++) {
            dataArray[i] = newBuffer.dequeue();
            assert(dataArray[i] == oldBuffer.m_buffer[i]);
        }
        return true;
    } else return false; // everything else
}

bool Tester::BufferListEnqueueDequeue(BufferList &bufferList, int dataCount) {
    int testArray[dataCount];

    for (int i = 0; i < dataCount; ++i) {
        testArray[i] = rand() % 100;
        bufferList.enqueue(testArray[i]);
    }
    for (int i = 0; i < dataCount; ++i) {
        assert(testArray[i] == bufferList.dequeue()); //***
    }
    return true;
}

bool Tester::BufferListDequeueException(BufferList &bufferlist, int dataCount) {
    try {
        Buffer bufferlist(dataCount);
        for (int i = 0; i < dataCount; ++i) {
            bufferlist.enqueue(rand() % 100);
        }
        for (int i = 0; i < dataCount + 1; ++i) {
            bufferlist.dequeue();
        }
    } catch (overflow_error e) {
        cout << e.what() << endl;
        return true;
    } catch (exception e) {
        cout << e.what() << endl;
    }
    return false;
}

bool Tester::BufferListCopyConstructor(const BufferList &oldBufferList) {
    BufferList newBufferList(oldBufferList);

    Buffer *oldBuffer = oldBufferList.m_cursor;
    Buffer *newBuffer = newBufferList.m_cursor;
    for (int i = 0; i < oldBufferList.m_listSize; ++i) {
        // case that both are empty
        if (oldBuffer->m_capacity == 0 && newBuffer->m_capacity == 0) return true;
            // the case that sizes are the same and the table pointers are not the same
        else if (oldBuffer->m_count == newBuffer->m_count && oldBuffer->m_buffer != newBuffer->m_buffer) {
            for (int i = 0; i < oldBuffer->m_count; i++) {
                if ((oldBuffer->m_buffer[i] != newBuffer->m_buffer[i])) {
                    return false;
                }
            }
            // clear new and check that data is still in old
            int dataArray[newBuffer->m_count];
            for (int i = 0; i < newBuffer->m_count; i++) {
                dataArray[i] = newBuffer->dequeue();
                assert(dataArray[i] == oldBuffer->m_buffer[i]);
            }
            return true;
        } else return false; // everything else
    }
    return false;
}

void Tester::BufferListCopyConstructorHelper(BufferList &oldBufferList, int dataCount) {
    if (dataCount > 0) {
        for (int i = 0; i < dataCount; ++i) {
            oldBufferList.enqueue(rand() % 100);
        }
    }
}

bool Tester::BufferListAssignmentOperator(const BufferList &oldBufferList) {
    BufferList newBufferList = BufferList(4);
    BufferListCopyConstructorHelper(newBufferList, 200);

    newBufferList = oldBufferList;

    Buffer *oldBuffer = oldBufferList.m_cursor;
    Buffer *newBuffer = newBufferList.m_cursor;
    for (int i = 0; i < oldBufferList.m_listSize; ++i) {
        // case that both are empty
        if (oldBuffer->m_capacity == 0 && newBuffer->m_capacity == 0) return true;
            // the case that sizes are the same and the table pointers are not the same
        else if (oldBuffer->m_count == newBuffer->m_count && oldBuffer->m_buffer != newBuffer->m_buffer) {
            for (int i = 0; i < oldBuffer->m_count; i++) {
                if ((oldBuffer->m_buffer[i] != newBuffer->m_buffer[i])) {
                    return false;
                }
            }
            // clear new and check that data is still in old
            int dataArray[newBuffer->m_count];
            for (int i = 0; i < newBuffer->m_count; i++) {
                dataArray[i] = newBuffer->dequeue();
                assert(dataArray[i] == oldBuffer->m_buffer[i]);
            }
            return true;
        } else return false; // everything else
    }
    return false;
}