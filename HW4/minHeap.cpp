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

    while (index != 0 && m_heap[getParent(index)] > m_heap[index]) {
        swap(m_heap[index], m_heap[getParent(index)]);
        index = getParent(index);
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
    m_size--;
    heapify(0);

    return rootValue;
}

void Heap::heapify(int index) {
    int left = getLeft(index);
    int right = getRight(index);

    int smallest = index;

    if (left < m_size && m_heap[left] < m_heap[index])
        smallest = left;
    if (right < m_size && m_heap[right] < m_heap[smallest])
        smallest = right;
    if (smallest != index) {
        swap(m_heap[index], m_heap[smallest]);
        heapify(smallest);
    }
}

int Heap::getParent(int i) {
    return (i - 1) / 2;
}

int Heap::getLeft(int i) {
    return (2 * i + 1);
}

int Heap::getRight(int i) {
    return (2 * i + 2);
}
