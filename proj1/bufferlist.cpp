#include "bufferlist.h"
BufferList::BufferList(int minBufCapacity){
    // **************************************
    // Implement the alternative constructor
    // **************************************
    if (minBufCapacity < 1){
        m_minBufCapacity = DEFAULT_MIN_CAPACITY;
    } else {
        m_minBufCapacity = minBufCapacity;
    }
    m_cursor = new Buffer(m_minBufCapacity);
    m_cursor->m_next = m_cursor;
    m_listSize = 1;
}

BufferList::~BufferList(){
    clear();
}

void BufferList::clear(){
    // *****************************
    // Implement clear() function
    // *****************************
    Buffer * currNode = m_cursor;
    Buffer * temp = m_cursor;

    while (currNode != nullptr){
        temp = currNode->m_next;
        currNode->clear();
        currNode = temp;
        m_cursor = nullptr;
    }
}

void BufferList::enqueue(const int& data) {
    // ****************************************************************************
    // Implement enqueue(...) function
    // we always insert at the back, that would be the cursor
    // if the current cursor is full we create a new node as cursor then we insert
    // ****************************************************************************
    try {
        m_cursor->enqueue(data);
    } catch (exception e){
        // make new buffer
        cout << "full!!" << endl;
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
        m_cursor->enqueue(data);
    }
     // refactor so we catch the exception from Buffer::enqueue(int data) adn that's when we add another node -- try/catch combo.
}

int BufferList::dequeue() {
    // *****************************
    // Implement dequeue() function
    // *****************************
    // need to delete old buffer here too
    try {
        m_cursor->m_next->dequeue();
    } catch (exception e) {
        // delete old buffer
        cout << "empty!!" << endl;
        Buffer *temp = m_cursor->m_next;
        m_cursor->m_next = m_cursor->m_next->m_next;
        m_listSize--;
        m_cursor->m_next->dequeue();
        delete temp; // need to deallocate memory
    }
    // refactor so we catch the exception from Buffer::enqueue(int data) adn that's when we add another node -- try/catch combo. 5

}

BufferList::BufferList(const BufferList & rhs){
    // *******************************
    // Implement the copy constructor
    // *******************************
}

const BufferList & BufferList::operator=(const BufferList & rhs){
    // ******************************
    // Implement assignment operator
    // ******************************
    return *this;
}

void BufferList::dump(){
    Buffer* temp = m_cursor->m_next;
    for(int i=0;i<m_listSize;i++){
        temp->dump();
        temp = temp->m_next;
        cout << endl;
    }
    cout << endl;
}