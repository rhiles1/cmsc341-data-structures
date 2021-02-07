#include "puzzle.h"

Puzzle::Puzzle(int size){
    if(size >= 0)
        m_size = size;
    else
        m_size = 0;
    makeMem();
    fill();
}

Puzzle::~Puzzle(){
    clear();
}

void Puzzle::clear(){
    if(m_size > 0){
        for (int i = 0; i < m_size; ++i) {
            delete[] m_table[i];
        }
        delete[] m_table;
    }
    m_size = 0;
}

void Puzzle::makeMem(){
    if(m_size > 0){
        m_table = new char * [m_size];
        for (int i = 0; i < m_size; ++i) {
            m_table[i] = new char[m_size];
        }
    }
}

Puzzle::Puzzle(const Puzzle& rhs){
    m_size = rhs.m_size;
    makeMem();
    int i=0;
    int j=0;
    while(i<m_size){
        while(j<m_size){
            m_table[i][j] = rhs.m_table[i][j];//find a random char from the chars list
            j++;
        }
        j=0;
        i++;
    }
}

const Puzzle& Puzzle::operator=(const Puzzle& rhs){
    if(&rhs != this){
        clear();
        m_size = rhs.m_size;
        makeMem();
        int i=0;
        int j=0;
        while(i<m_size){
            while(j<m_size){
                m_table[i][j] = rhs.m_table[i][j];//find a random char from the chars list
                j++;
            }
            j=0;
            i++;
        }
    }
    else{
        throw std::runtime_error("Can't self assign!");
    }
}

void Puzzle::dump(){
    if (m_size > 0){
        int i=0;
        int j=0;
        while(i<m_size){
            while(j<m_size){
                cout << m_table[i][j] << " ";
                j++;
            }
            cout << endl;
            j=0;
            i++;
        }
        cout << endl;
    }
}

void Puzzle::fill(){
    srand(time(NULL));//create the seed value using the current time
    int i=0;
    int j=0;
    while(i<m_size){
        while(j<m_size){
            m_table[i][j] = ALPHA[rand() % MAX];//find a random char from the chars list
            j++;
        }
        j=0;
        i++;
    }
}