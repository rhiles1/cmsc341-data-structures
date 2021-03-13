#include "buffer.h"

Buffer::Buffer(int capacity) {
    if (capacity < 1) {
        // if cap < 1, don't allocate mem. & m_cap. = 0
        m_capacity = 0;
    } else {
        m_capacity = capacity;
        m_buffer = new int[m_capacity];
    }
    m_start = 0;
    m_end = 0;
    m_count = 0;
    m_next = nullptr;
}

Buffer::~Buffer() {
    clear();
}

void Buffer::clear() {
    if (m_capacity > 0)
        delete[] m_buffer;
    m_buffer = nullptr;
    m_start = 0;
    m_end = 0;
    m_count = 0;
    m_capacity = 0;
}

int Buffer::count() { return m_count; }

int Buffer::capacity() { return m_capacity; }

bool Buffer::full() {
    if (m_count >= m_capacity) return true;
    else return false;
}

bool Buffer::empty() {
    if (m_count <= 0) return true;
    else return false;
}

void Buffer::enqueue(int data) {
    if (full()) throw overflow_error("Array is already full!!");
    if (m_count != 0) m_end++;
    m_buffer[m_end] = data;
    m_count++;
}

int Buffer::dequeue() {
    if (m_count <= 0) {
        throw overflow_error("Array is already empty!!");
    }
    int toReturn = m_buffer[m_start];
    // m_buffer[m_start] = 0;
    m_start++;
    m_count--;
    // delete something here
    // also deallcate old buffer is necessary here
    return toReturn;
}

Buffer::Buffer(const Buffer &rhs) {
    // *******************************
    // Implement the copy constructor
    // *******************************
    m_capacity = rhs.m_capacity;
    m_start = rhs.m_start;
    m_end = rhs.m_end;
    m_count = rhs.m_count;
    if (rhs.m_capacity >= 1) {
        m_buffer = new int[m_capacity];
        for (int i = m_start; i < m_end + 1; ++i) {
            m_buffer[i] = rhs.m_buffer[i];
        }
    }
}

const Buffer &Buffer::operator=(const Buffer &rhs) {
    // ******************************
    // Implement assignment operator
    // ******************************
    if (this != &rhs) {
        this->clear();
        m_capacity = rhs.m_capacity;
        m_start = rhs.m_start;
        m_end = rhs.m_end;
        m_count = rhs.m_count;
        if (m_capacity >= 1) {
            m_buffer = new int[m_capacity];
            for (int i = m_start; i < m_end + 1; ++i) {
                m_buffer[i] = rhs.m_buffer[i];
            }
        }
    }
    return *this;
}

void Buffer::dump() {
    int start = m_start;
    // int end = m_end; unused
    int counter = 0;
    cout << "Buffer size: " << m_capacity << " : ";
    if (!empty()) {
        while (counter < m_count) {
            cout << m_buffer[start] << "[" << start << "]" << " ";
            start = (start + 1) % m_capacity;
            counter++;
        }
        cout << endl;
    } else cout << "Buffer is empty!" << endl;
}