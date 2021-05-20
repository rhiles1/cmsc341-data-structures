#include <iostream>
#include <vector>

using namespace std;

class DisjointSet {
public:
    DisjointSet() {
        array = vector<int>();
    }

    int makeSet() {
        array.push_back(-1);
        return array.size() - 1;
    }

    int unionSets(int set1, int set2) {
        // returns the name of the new set resulting from the union
        // does union by rank on the HEIGHT
        // team merge operation
        // bigger team absorbs smaller team
        int setOne = find(set1);
        int setTwo = find(set2);

        if (setOne == setTwo)
            return 0;

        if (array[setOne] < array[setTwo]) { // set one bigger case
            array[setTwo] = setOne; // points to new array index
        } else if (array[setOne] > array[setTwo]) { // set two bigger case
            array[setOne] = setTwo; // points to new array index
        } else { // equals case (worst case)
            array[setTwo]--; // updates new team height
            array[setOne] = setTwo; // points to new array index
        }
    }

    int find(int item) {
        // implement me
        // takes an item and tells you what set it's in
        // set name is the index of the team leader

        if (array[item] < 0) { // base case
            return item; // returns index
        } else {
            return array[item] = find(array[item]); // recursively finds by parent
        }
    }

    void dump() {
        for (int i = 0; i < array.size(); ++i) {
            cout << i << ": " << array[i] << endl;
        }
    }

private:
    vector<int> array;
};

int main() {
    // Initial tests
    DisjointSet set;
    for (int i = 0; i < 16; ++i) {
        set.makeSet();
    }
    cout << "Dump 1: " << endl;
    set.dump();
    for (int i = 0; i < 16; ++i) {
        if (i < 14) {
            set.unionSets(i, i+2);
        }
    }
    cout << "Dump 2: " << endl;
    set.dump();
    for (int i = 0; i < 16; ++i) {
        if (i < 14) {
            set.unionSets(i, i+1);
        }
    }
    cout << "Dump 3: " << endl;
    set.dump();
    set.find(0);
    cout << "Final dump!" << endl;
    set.dump();

    // #2
    DisjointSet set2;
    for (int i = 0; i < 4; ++i) {
        set2.makeSet();
    }
    for (int i = 1; i < 4; ++i) {
        set2.unionSets(0, i);
    }
    set2.dump();
}

// seg fault
// 1. wild pointer dereference
// 2. nullptr
// 3. dangling pointer dereference
// 4. 'manually created' wild point ex. int * ptr = 72398728937;
// 5. array access issues (out of bounds)