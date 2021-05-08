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
        // neeeds to support union by rank
        // array index is the "node" array value @ index is the pointer.  when pointer < -1 it's the size/height/rank of that disjoint set
    }

    int find(int item) {
        // needs to support path compression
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
    DisjointSet set;
    for (int i = 0; i < 16; ++i) {
        set.makeSet();
    }
    cout << "Dump 1: " << endl;
    set.dump();
    for (int i = 0; i < 16; ++i) {
        if (i < 14) {
            set.unionSets(i, i + 2);
        }
    }
    cout << "Dump 2: " << endl;
    set.dump();
    for (int i = 0; i < 16; ++i) {
        if (i < 14) {
            set.unionSets(i, i + 1);
        }
    }
    cout << "Dump 3: " << endl;
    set.dump();
    return 0;
}