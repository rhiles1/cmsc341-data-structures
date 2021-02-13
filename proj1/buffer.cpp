#include "buffer.h"

Buffer::Buffer(int capacity){
    if (capacity < 1){
        m_capacity = 0;
    } else {
        m_capacity = capacity;
    }
    m_start = 0;
    m_end = 0;
    m_count = 0;
    m_buffer = new int[m_capacity];
}

void Buffer::clear(){
    // ***********************************
    // Implement clear() function
    // No need to set m_next to nullptr, 
    // it will be handled by linked list,
    // because it is used by linked list
    // ***********************************
}

Buffer::~Buffer(){
    clear();
}

int Buffer::count(){return m_count;}

int Buffer::capacity(){return m_capacity;}

bool Buffer::full(){
    if (m_count >= capacity()) return true;
    else return false;
}

bool Buffer::empty(){
    // **************************
    // Implement empty() function
    // **************************
}

void Buffer::enqueue(int data){
    m_buffer[m_end] = data;
    m_end++;
    m_count++;
}

int Buffer::dequeue(){
    int toReturn = m_buffer[m_start];
    m_start++;
    m_count--;
    // delete something here
    // also deallcate old buffer is necessary here
    return toReturn;
}

Buffer::Buffer(const Buffer & rhs){
    // *******************************
    // Implement the copy constructor
    // *******************************
}

const Buffer & Buffer::operator=(const Buffer & rhs){
    // ******************************
    // Implement assignment operator
    // ******************************
    return *this;
}

void Buffer::dump(){
    int start = m_start;
    int end = m_end;
    int counter = 0;
    cout << "Buffer size: " << m_capacity << " : ";
    if (!empty()){
        while(counter < m_count){
            cout << m_buffer[start] << "[" << start << "]" << " ";
            start = (start + 1) % m_capacity;
            counter++;
        }
        cout << endl;
    }
    else cout << "Buffer is empty!" << endl;
}