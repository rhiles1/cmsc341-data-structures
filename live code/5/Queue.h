#ifndef STACK_QUEUE_H
#define STACK_QUEUE_H

class Queue{
public:
    Queue(int capacity);

    ~Queue();

    void enqueue(int data);
    int dequeue();
    bool isEmpty();
    bool isFull();
    void clear();

private:
    int size, capacity, start, end, *array;
};

#endif