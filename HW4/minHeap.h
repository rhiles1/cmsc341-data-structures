class Heap {
public:
    Heap(int capacity);
    ~Heap();
    void enqueue(int key);
    int dequeue();
    void heapify(int index);


    int *m_heap;
    int m_size;
    int m_capacity;

    int getParent(int i);
    int getLeft(int i);
    int getRight(int i);
};