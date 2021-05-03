#include <stdexcept>
#include "minHeap.h"

using namespace std;

Heap::Heap(int capacity) {
    m_size = 0;
    m_capacity = capacity;
    m_heap = new int[m_capacity];
}

Heap::~Heap() {

}

void Heap::enqueue(int key) {
    if (m_size >= m_capacity)
        throw overflow_error("generic error message goes here");

    int index = m_size;
    m_heap[index] = key;
    m_size++;

    while (index != 0 && m_heap[getParentIndex(index)] > m_heap[index]) {
        swap(m_heap[index], m_heap[getParentIndex(index)]);
        index = getParentIndex(index);
    }
}

int Heap::dequeue() {
    if (m_size <= 0)
        throw underflow_error("generic error message goes here");

    if (m_size == 1) {
        m_size--;
        return m_heap[0];
    }

    int rootValue = m_heap[0];
    m_heap[0] = m_heap[m_size - 1];
    m_heap[m_size] = 0;
    m_size--;
    heapify(0); // re-balances upon dequeue

    return rootValue;
}

void Heap::heapify(int currIndex) { // ensures heap property is maintained
    int leftIndex = getLeftChildIndex(currIndex);
    int rightIndex = getRightChildIndex(currIndex);
    int smallestIndex = currIndex;

    if (m_heap[leftIndex] < m_heap[currIndex] && leftIndex < m_size)
        smallestIndex = leftIndex;
    if (m_heap[rightIndex] < m_heap[smallestIndex] && rightIndex < m_size)
        smallestIndex = rightIndex;
    if (smallestIndex != currIndex) { // ensure the index with the smallest value is the 'parent' (i.e. enforces min heap property)
        swap(m_heap[currIndex], m_heap[smallestIndex]);
        heapify(smallestIndex);
    }
}

int Heap::getParentIndex(int i) { // parent index getter
    return (i - 1) / 2;
}

int Heap::getLeftChildIndex(int i) { // left child index getter
    return (2 * i + 1);
}

int Heap::getRightChildIndex(int i) { // right child index getter
    return (2 * i + 2);
}

int Heap::getSize() { // size getter
    return m_size;
}
