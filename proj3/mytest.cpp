// compiled on GL using: g++ -Wall -o mytest mytest.cpp rqueue.cpp

// CMSC 341 - Spring 2021 - Project 3
// driver.cpp: sample driver for the RQueue class.

#include "rqueue.h"

using namespace std;
// Priority functions compute an integer priority for a student. Internal
// computations may be floating point, but must return an integer.

int priorityFn1(const Student &student);

int priorityFn2(const Student &student);

class Tester { // this is your tester class, you add your test functions in this class
public:
    bool testCopyConstructor(const RQueue &queue);

    bool testAssignmentOperator(const RQueue &queue);

    bool testMergeDifferentQueues(RQueue &q1, RQueue &q2);

    bool testDequeueEmptyQueue(RQueue &q1);

    void fillWithStudents(RQueue &q1, int numStudents);

    void measureInsertionTime(int numTrials, int N);

    bool checkBTs(Node *LHS, Node *RHS);
};

int main() {
    { // default tests
        RQueue queue1(priorityFn1);
        RQueue queue2(priorityFn1);

        // Create some test students and insert them into the queue
        // Student(string name, int priority, int year, int major, int group)
        Student student1("Sam", 1, 1, 1, 1);
        Student student2("Liz", 5, 1, 2, 0);
        Student student3("Nick", 2, 0, 0, 0);
        Student student4("Eva", 4, 3, 2, 1);

        queue1.insertStudent(student3);
        queue1.insertStudent(student1);
        queue1.insertStudent(student2);
        queue1.insertStudent(student4);

        std::cout << "\nqueue1 dump after inserting 4 students (Nick, Sam, Liz, Eva):" << std::endl;
        queue1.dump();

        Student student5("John", 6, 3, 2, 1);
        Student student6("Mia", 3, 0, 0, 0);

        queue2.insertStudent(student5);
        queue2.insertStudent(student6);

        std::cout << "\nqueue2 dump after inserting 2 students (John, Mia):" << std::endl;
        queue2.dump();

        queue1.mergeWithQueue(queue2);

        // Print the queue, change priority function, print again, change
        // again, print again.  Changing the priority function should cause
        // the heap to be rebuilt.

        std::cout << std::endl << "Contents of queue1 after merging with queue2:\n";
        queue1.printStudentQueue();
        std::cout << "\nDump queue1 after merging with queue2:\n";
        queue1.dump();

        queue1.setPriorityFn(priorityFn2);

        std::cout << std::endl << "Contents of queue1 after changing the priority function to priorityFn2:\n";
        queue1.printStudentQueue();
        std::cout << "\nDump queue1 after changing the priority function to priorityFn2:\n";
        queue1.dump();

        queue1.setPriorityFn(priorityFn1);

        std::cout << std::endl << "Contents of queue1 after changing the priority function back to priorityFn1:\n";
        queue1.printStudentQueue();
        std::cout << "\nDump queue1 after changing the priority function back to priorityFn1:\n";
        queue1.dump();

        // Remove and print students in priority order

        std::cout << "\nFinal queue1 in priority order:\n";
        while (queue1.numStudents() > 0) {
            Student student = queue1.getNextStudent();
            std::cout << "[" << priorityFn1(student) << "] " << student << std::endl;
        }
    }
    Tester tester;
    Student student1("Student One", 1, 0, 2, 1);
    Student student2("Student Two", 3, 2, 1, 0);
    Student student3("Student Three", 4, 1, 0, 0);
    Student student4("Student Four", 2, 3, 1, 1);

    RQueue q1(priorityFn1);
    q1.insertStudent(student3);
    q1.insertStudent(student1);
    q1.insertStudent(student2);
    q1.insertStudent(student4);

    RQueue q2(priorityFn2);
    q2.insertStudent(student3);
    q2.insertStudent(student1);
    q2.insertStudent(student2);
    q2.insertStudent(student4);
    { // copy constructor
        cout << "Test case, Copy Constructor: same members, same size, different pointers (deep copy):" << endl;
        if (tester.testCopyConstructor(q1)) cout << "Copy constructor passed!" << endl;
        else cout << "Copy constructor failed!" << endl;
    }
    { // assignment operator
        cout << "Test case, Assignment Operator: same members, same size, different pointers (deep copy):" << endl;
        if (tester.testAssignmentOperator(q1)) cout << "Assignment Operator passed!" << endl;
        else cout << "Assignment Operator failed!" << endl;
    }
    { // merge queues with different priority fncs. => domain error
        cout << "Test case, Merge Different Queues" << endl;
        if (tester.testMergeDifferentQueues(q1, q2)) cout << "Merge Different Queues passed!" << endl;
        else cout << "Merge Different Queues failed!" << endl;
    }
    { // dequeue an empty queue => domain error
        cout << "Test case, Dequeue Empty Queue" << endl;
        if (tester.testDequeueEmptyQueue(q1)) cout << "Dequeue Empty Queue passed!" << endl;
        else cout << "Dequeue Empty Queue failed!" << endl;
    }
    { // insertion and extraction times
        cout << "Measuring the efficiency of insertion functionality: " << endl;
        int M = 5;//number of trials
        int N = 1000;//original input size
        tester.measureInsertionTime(M, N);
    }
    return 0;
}

int priorityFn1(const Student &student) {
    //priority value is determined based on some criteria
    //priority value falls in the range [0-6]
    //the smaller value means the higher priority
    int priority = student.getYear() + student.getMajor() + student.getGroup();
    return priority;
}

int priorityFn2(const Student &student) {
    //priority is determined by an officer in registrar office
    //priority value falls in the range [0-6]
    //the smaller value means the higher priority
    return student.getPriority();
}

bool Tester::testCopyConstructor(const RQueue &queue) {
    RQueue copy(queue);
    if (queue._size == 0 && copy._size == 0) return true; // empty case
    else if (queue._size == copy._size &&
             queue._heap != copy._heap) { // sizes are same, _heap points aren't the same same
        if (checkBTs(copy._heap, queue._heap)) // check if values are same && pointers are different
            return false;
        return true;
    } else return false; // everything else
}

bool Tester::testAssignmentOperator(const RQueue &queue) {
    RQueue copy(priorityFn1);
    Tester tester;
    tester.fillWithStudents(copy, 4);

    copy = queue;
    if (queue._size == 0 && copy._size == 0) return true; // empty case
    else if (queue._size == copy._size &&
             queue._heap != copy._heap) { // sizes are same, _heap points aren't the same same
        if (checkBTs(copy._heap, queue._heap)) // check if values are same && pointers are different
            return false;
        return true;
    } else return false; // everything else
}

bool Tester::checkBTs(Node *LHS, Node *RHS) {
    if (LHS == nullptr && RHS == nullptr) // empty case
        return true;
    if (LHS != nullptr && RHS != nullptr) // non empty case
    {
        return
                (
                        LHS->_student._group == RHS->_student._group &&
                        LHS->_student._major == RHS->_student._major &&
                        LHS->_student._name == RHS->_student._name &&
                        LHS->_student._priority == RHS->_student._priority &&
                        LHS->_student._year == RHS->_student._year &&
                        checkBTs(LHS->_left, RHS->_left) &&
                        checkBTs(LHS->_right, RHS->_right)
                );
    }

    return false; // everything else
}

void Tester::fillWithStudents(RQueue &q1, int numStudents) {
    for (int i = 0; i < numStudents; ++i) {
        Student student1(to_string(numStudents), rand()%4, 1, 1, 1);
        q1.insertStudent(student1);
    }
}

bool Tester::testMergeDifferentQueues(RQueue &q1, RQueue &q2) {
    try {
        q1.mergeWithQueue(q2);
        return false;
    } catch (const domain_error & e) {
        cout << e.what() << endl;
        return true;
    }
}

bool Tester::testDequeueEmptyQueue(RQueue &q1) {
    try {
        int size = q1._size;
        for (int i = 0; i < size+1; ++i) {
            q1.getNextStudent();
        }
        return false;
    } catch (const domain_error & e) {
        cout << e.what() << endl;
        return true;
    }
}

void Tester::measureInsertionTime(int numTrials, int N) {
    int originalN = N;
    const int a = 2; // scaling factor for input size
    double T = 0.0; // to store running times
    clock_t start, stop; // stores the clock ticks while running the program

    RQueue q1(priorityFn1); // the algorithm to be analyzed for efficiency
    for (int k=0;k<numTrials-1;k++)
    {
        start = clock();
        fillWithStudents(q1, N);

        stop = clock();
        T = stop - start; // number of clock ticks the algorithm took
        cout << "Inserting " << N << " members took " << T << " clock ticks ("<< T/CLOCKS_PER_SEC << " seconds)!" << endl;
        N = N * a; // increase the input size by the scaling factor
    }

    for (int k=0;k<numTrials-1;k++)
    {
        start = clock();
        for (int i = 0; i < originalN; ++i) {
            q1.getNextStudent();
        }

        stop = clock();
        T = stop - start; // number of clock ticks the algorithm took
        cout << "Removing " << originalN << " members took " << T << " clock ticks ("<< T/CLOCKS_PER_SEC << " seconds)!" << endl;
        originalN = originalN * a; // increase the input size by the scaling factor
    }
}
