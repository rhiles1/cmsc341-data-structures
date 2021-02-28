#include "bufferlist.h"
#include <assert.h>

class Tester{
public:
    bool BufferEnqueueDequeue(Buffer &buffer, int dataCount);
    bool BufferEnqueueFull(int size);
    bool BufferCopyConstructor(const Buffer &buffer);
    void BufListEnqueuePerformance(int numTrials, int N);
    bool BufferEnqueueException(Buffer &buffer, int dataCount);
    bool BufferDequeueException(Buffer &buffer, int dataCount);
};
int main(){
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
        if (tester.BufferEnqueueDequeue(buffer, bufferSize/2))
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
        Buffer buffer(bufferSize);
        //testing Buffer class copy constructor with buffer size greater than one
        cout << "\nTest case: Buffer class: Copy constructor, valid buffer size:\n";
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
//    {
//        Buffer buffer(bufferSize);
//        //Measuring the efficiency of insertion functionality
//        cout << "\nMeasuring the efficiency of insertion functionality:" << endl;
//        int M = 5;//number of trials
//        int N = 10000;//original input size
//        tester.BufListEnqueuePerformance(M, N); //TODO: Implement!
//    }
//    { // TODO: Fix Mem. leak!
//        //an example of BufferList::dump()
//        cout << "\nHere is an example of a linked list:" << endl;
//        BufferList bufferList(5);
//        for (int i=40;i>0;i--)
//            bufferList.enqueue(i);
//        bufferList.dump();
//    }
    return 0;
}

bool Tester::BufferEnqueueFull(int size){
    Buffer aBuffer(size);
    for (int i=0;i<size;i++)
        aBuffer.enqueue(i);
    try{
        //trying to insert in a full buffer
        aBuffer.enqueue(size+1);
    }
    catch(overflow_error &e){
        //the exception that we expect
        return true;
    }
    catch(...){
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

bool Tester::BufferCopyConstructor(const Buffer &oldBuffer) {
    Buffer newBuffer(oldBuffer);
    // case that both are empty
    if (oldBuffer.m_capacity == 0 && newBuffer.m_capacity == 0) return true;
    // the case that sizes are the same and the table pointers are not the same
    else if (oldBuffer.m_count == newBuffer.m_count && oldBuffer.m_buffer != newBuffer.m_buffer){
        for (int i = 0; i < oldBuffer.m_count; i++){
            for (int j = 0; j < oldBuffer.m_count; j++)
            {
                if ((oldBuffer.m_buffer[i] != newBuffer.m_buffer[i])){
                    return false;
                }
            }
        }
        return true;
    }
    else return false; // everything else
}

void Tester::BufListEnqueuePerformance(int numTrials, int N) {

}

bool Tester::BufferEnqueueException(Buffer &buffer, int dataCount) {
    try {
        Tester tester;
        Buffer buffer(dataCount);
        for (int i = 0; i < dataCount+1; ++i) {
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
        for (int i = 0; i < dataCount+1; ++i) {
            buffer.dequeue();
        }
    } catch (overflow_error e) {
        cout << e.what() << endl;
        return true;
    } catch (exception e) {
        cout << e.what() << endl;
    }
    return false;}
