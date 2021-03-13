#include "bufferlist.h"

BufferList::BufferList(int minBufCapacity) {
    // **************************************
    // Implement the alternative constructor
    // **************************************
    if (minBufCapacity < 1) {
        m_minBufCapacity = DEFAULT_MIN_CAPACITY;
    } else {
        m_minBufCapacity = minBufCapacity;
    }
    m_cursor = new Buffer(m_minBufCapacity);
    m_cursor->m_next = m_cursor;
    m_listSize = 1;
}

BufferList::~BufferList() {
    clear();
}

void BufferList::clear() {
    Buffer *currNode = m_cursor;
    Buffer *afterCurrNode = m_cursor;
    for (int i = 0; i < m_listSize; ++i) {
        afterCurrNode = currNode->m_next;
        delete currNode;
        currNode = afterCurrNode;
    }
    m_cursor = nullptr;
    m_listSize = 0;
    m_minBufCapacity = 0;
}

void BufferList::enqueue(const int &data) {
    // ****************************************************************************
    // Implement enqueue(...) function
    // we always insert at the back, that would be the cursor
    // if the current cursor is full we create a new node as cursor then we insert
    // ****************************************************************************
    try {
        if (m_cursor->full()) {
            Buffer *temp = m_cursor->m_next;
            Buffer *newBuffer = nullptr;
            if ((m_cursor->capacity() * INCREASE_FACTOR) <= (m_minBufCapacity * MAX_FACTOR)) {
                newBuffer = new Buffer(m_cursor->capacity() * INCREASE_FACTOR);
            } else {
                newBuffer = new Buffer(m_minBufCapacity);
            }
            m_cursor->m_next = newBuffer;
            m_cursor = newBuffer;
            m_cursor->m_next = temp;
            m_listSize++;
        }
        m_cursor->enqueue(data);
    } catch (const exception &e) {
        cout << e.what() << endl;
    }
}

int BufferList::dequeue() {
    // *****************************
    // Implement dequeue() function
    // *****************************
    // need to delete old buffer here too
    if (m_listSize != 0) {
        try {
            int toReturn = m_cursor->m_next->dequeue();
            if (m_cursor->m_next->empty()) {
                Buffer *temp = m_cursor->m_next;
                m_cursor->m_next = m_cursor->m_next->m_next;
                m_listSize--;
                delete temp;
            }
            return toReturn;
        } catch (const exception &e) {
            cout << e.what() << endl;
        }
    } else {
        throw underflow_error("Buffer List Empty");
    }
    return 0; // dummy return
}

BufferList::BufferList(const BufferList &rhs) {
    m_minBufCapacity = rhs.m_minBufCapacity;
    m_listSize = rhs.m_listSize;
    m_cursor = nullptr;

    Buffer *currNode = rhs.m_cursor;
    Buffer *currNodeLhs = m_cursor;
    for (int i = 0; i < m_listSize; ++i) {
        Buffer *newNode = new Buffer(m_minBufCapacity);
        newNode->m_capacity = currNode->m_capacity;
        newNode->m_start = currNode->m_start;
        newNode->m_end = currNode->m_end;
        newNode->m_count = currNode->m_count;
        if (currNode->m_capacity >= 1) {
            delete[] newNode->m_buffer;
            newNode->m_buffer = new int[newNode->m_capacity];
            for (int i = newNode->m_start; i < newNode->m_end + 1; ++i) {
                newNode->m_buffer[i] = currNode->m_buffer[i];
            }
        }
        if (m_cursor == nullptr) {
            m_cursor = newNode;
            currNodeLhs = m_cursor;
        } else {
            currNodeLhs->m_next = newNode;
            currNodeLhs = currNodeLhs->m_next;
        }
        currNode = currNode->m_next;
    }
}

const BufferList &BufferList::operator=(const BufferList &rhs) {
    if (this != &rhs) {
        this->clear();
        m_minBufCapacity = rhs.m_minBufCapacity;
        m_listSize = rhs.m_listSize;
        m_cursor = nullptr;

        Buffer *currNode = rhs.m_cursor;
        Buffer *currNodeLhs = m_cursor;
        for (int i = 0; i < m_listSize; ++i) {
            Buffer *newNode = new Buffer(m_minBufCapacity);
            newNode->m_capacity = currNode->m_capacity;
            newNode->m_start = currNode->m_start;
            newNode->m_end = currNode->m_end;
            newNode->m_count = currNode->m_count;
            if (currNode->m_capacity >= 1) {
                delete[] newNode->m_buffer;
                newNode->m_buffer = new int[newNode->m_capacity];
                for (int i = newNode->m_start; i < newNode->m_end + 1; ++i) {
                    newNode->m_buffer[i] = currNode->m_buffer[i];
                }
            }

            if (m_cursor == nullptr) {
                m_cursor = newNode;
                currNodeLhs = m_cursor;
            } else {
                currNodeLhs->m_next = newNode;
                currNodeLhs = currNodeLhs->m_next;
            }
            currNode = currNode->m_next;
        }
    }
    return *this;

}

void BufferList::dump() {
    Buffer *temp = m_cursor->m_next;
    for (int i = 0; i < m_listSize; i++) {
        temp->dump();
        temp = temp->m_next;
        cout << endl;
    }
    cout << endl;
}