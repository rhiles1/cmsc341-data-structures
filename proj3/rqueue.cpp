// CMSC 341 - Spring 2021 - Project 3
// RQueue: 

#include "rqueue.h"

using namespace std;
using std::cout;
using std::endl;
using std::domain_error;

RQueue::RQueue(prifn_t priFn) {
    _heap = nullptr;
    _size = 0;
    priority = priFn;
}

RQueue::~RQueue() {
    clear();
    _heap = nullptr;
    _size = 0;
    priority = nullptr;
}

RQueue::RQueue(const RQueue &rhs) {
    _heap = nullptr;
    _size = 0;
    priority = rhs.priority;
    postOrderCopy(rhs._heap);
}

RQueue &RQueue::operator=(const RQueue &rhs) {
    if (this != &rhs) { // self-assignment check
        clearHelper(_heap); // clears LHS
        _heap = nullptr;
        _size = 0;
        priority = rhs.priority;
        postOrderCopy(rhs._heap);
    }
    return *this;
}

void RQueue::insertStudent(const Student &input) {
    Node *newStudent = new Node(input);
    _heap = insertHelper(_heap, newStudent);
    _size++;
}

Node *RQueue::insertHelper(Node *leftHeap, Node *rightHeap) {
    if (leftHeap == nullptr) // left heap empty case
        return rightHeap;

    if (rightHeap == nullptr) // right heap empty case
        return leftHeap;

    if (priority(leftHeap->_student) > priority(rightHeap->_student)) // left heap bigger case
        swap(leftHeap, rightHeap);

    swap(leftHeap->_left, leftHeap->_right); // switch left->left and right->right

    leftHeap->_left = insertHelper(rightHeap, leftHeap->_left); // merge right and left->left and make result left->left

    return leftHeap;
}

Student RQueue::getNextStudent() {
    if (_heap == nullptr)
        throw domain_error("Queue is empty!");

    Node *oldRoot = _heap;
    Student tempStudent = _heap->_student;
    bumpRoot();

    delete oldRoot;

    return tempStudent;
}


void RQueue::mergeWithQueue(RQueue &rhs) {
    if (priority != rhs.priority)
        throw domain_error("Priority functions don't match");

    _heap = insertHelper(_heap, rhs._heap);
    _size += rhs._size;
    rhs._heap = nullptr;
    rhs._size = 0;
}

void RQueue::clear() {
    clearHelper(_heap);
}

void RQueue::clearHelper(Node *currNode) {
    if (currNode == nullptr)
        return;

    clearHelper(currNode->_left);

    clearHelper(currNode->_right);

    delete currNode;
}

int RQueue::numStudents() const {
    return _size;
}

void RQueue::printStudentQueue() const {
    printPreorder(_heap);
}

prifn_t RQueue::getPriorityFn() const {
    return priority;
}

void RQueue::setPriorityFn(prifn_t priFn) {
    priority = priFn;

    RQueue newQueue = RQueue(priFn); // rebuild
    while (_heap != nullptr) {
        Node *tempNode = _heap;
        bumpRoot();
        newQueue.insertStudent(tempNode->_student);
        delete tempNode;
    }
    mergeWithQueue(newQueue);
}

// for debugging
void RQueue::dump() const {
    if (_size == 0) {
        cout << "Empty skew heap.\n";
    } else {
        dump(_heap);
        cout << endl;
    }
}

// for debugging
void RQueue::dump(Node *pos) const {
    if (pos != nullptr) {
        cout << "(";
        dump(pos->_left);
        cout << priority(pos->_student) << ":" << pos->_student.getName();
        dump(pos->_right);
        cout << ")";
    }
}

void RQueue::bumpRoot() {
    Node *tempNode = _heap;

    _heap = _heap->_left;
    _heap = insertHelper(_heap, tempNode->_right);
    _size--;
}

void RQueue::postOrderCopy(Node *currNode) {
    if (currNode == nullptr)
        return;

    postOrderCopy(currNode->_left);
    postOrderCopy(currNode->_right);
    insertStudent(currNode->_student);
}

void RQueue::printPreorder(Node *currNode) const {
    if (currNode == nullptr)
        return;

    cout << currNode->_student << endl;

    printPreorder(currNode->_left);
    printPreorder(currNode->_right);
}

// overloaded insertion operator for Student class
ostream &operator<<(ostream &sout, const Student &student) {
    sout << "Student: " << student.getName() << ", priority: " << student.getPriority()
         << ", year: " << student.getYear() << ", major: " << student.getMajorStr()
         << ", group: " << student.getGroupStr();
    return sout;
}

// overloaded insertion operator for Node class
ostream &operator<<(ostream &sout, const Node &node) {
    sout << node.getStudent();
    return sout;
}