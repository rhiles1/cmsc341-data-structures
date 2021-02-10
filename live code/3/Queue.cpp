#include <exception>
#include "Queue.h"

Queue::Queue(int capacity) {
    array = new int[capacity];
    this->capacity = capacity;
    start = 0;
    end = 0;
    size = 0;
}

Queue::~Queue() {

}

void Queue::enqueue(int data) {
    if(size == capacity){
        throw std::exception();
    }
    array[end] = data;
    end++;
    size++;
}

int Queue::dequeue() {
    int toReturn = array[start];
    start++;
    size--;
    return toReturn;
}

bool Queue::isEmpty() {
    return false;
}

bool Queue::isFull() {
    return false;
}

void Queue::clear() {

}

// in order to implement a circular queue we need to check capacity at enqueue and dequeue
