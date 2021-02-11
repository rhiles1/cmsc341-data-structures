#include <bits/stdc++.h> // used the STL library
using namespace std;

int main() {
    const int CAPACITY = 10;
    int valueWeWantToScanFor = 34;

    stack<int>S;
    queue<int>Q;

    for (int i = 0; i < CAPACITY; ++i) {
        S.push(i);
    }

    // STEP ONE : PUT EVERYTHING IN Q AND CHECK FOR VALUE
    for (int i = 0; i < CAPACITY; ++i) {
        int checker = S.top(); // store in checker
        S.pop(); // remove last element

        if(checker == valueWeWantToScanFor){
            // do something cool
        }
        Q.push(checker);
    }

    // STEP TWO : PUT EVERYTHING BACK IN S
    for (int i = 0; i < CAPACITY; ++i) {
        S.push(Q.front());
        Q.pop();
    }

    // STEP THREE : PUT EVERYTHING BACK IN Q
    for (int i = 0; i < CAPACITY; ++i) {
        Q.push(S.top());
        S.pop();
    }

    // STEP FOUR : PUT EVERYTHING BACK IN S
    for (int i = 0; i < CAPACITY; ++i) {
        S.push(Q.front());
        Q.pop();
    }

    return 0;
}
