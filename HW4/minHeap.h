class Heap {
public:
    Heap(int capacity);
    ~Heap();
    void enqueue(int key);
    int dequeue();
    void heapify(int currIndex);
    int getParentIndex(int i);
    int getLeftChildIndex(int i);
    int getRightChildIndex(int i);
    int getSize();
private:
    int *m_heap;
    int m_size;
    int m_capacity;
};