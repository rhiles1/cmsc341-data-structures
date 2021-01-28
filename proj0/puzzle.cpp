#include "puzzle.h"
Puzzle::Puzzle(int size){
    // *************************************
    // Implement the alternative constructor
    // *************************************
}
Puzzle::~Puzzle(){
    clear();
}
void Puzzle::clear(){
    // ***************************
    // Implement clear() function
    // ***************************
}
void Puzzle::makeMem(){
    // ****************************
    // Implement makeMem() function
    // ****************************
}
Puzzle::Puzzle(const Puzzle& rhs){
    // ***************************
    // Implement copy constructor
    // ***************************
}
const Puzzle& Puzzle::operator=(const Puzzle& rhs){
    // *****************************
    // Implement assignment operator
    // *****************************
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