#include <iostream>

using namespace std;

class Bloom {
public:
    Bloom(int capacity) {
        m_array = new bool[capacity];
        m_cap = capacity;
    }

    void insert(int number);

    bool find(int number);

private:
    bool *m_array;
    int m_cap;

    int firstHash(int key);

    int secondHash(int key);

    int thirdHash(int key);
};

int mad(int a, int b, int key) {
    return (a * key + b) % 32749;
}

int Bloom::firstHash(int key) {
    return mad(4363, 5231, key);
}

int Bloom::secondHash(int key) {
    return mad(1307, 7019, key);
}

int Bloom::thirdHash(int key) {
    return mad(1069, 3301, key);
}

void Bloom::insert(int number) {
    m_array[firstHash(number)] = true;
    m_array[secondHash(number)] = true;
    m_array[thirdHash(number)] = true;
}

bool Bloom::find(int number) {
    if (m_array[firstHash(number)] && m_array[secondHash(number)] && m_array[thirdHash(number)]) {
        return true;
    }
    return false;
}

int main() {
    cout << "hello world" << endl;
    Bloom tester(10000);
    for (int i = 0; i < 100; ++i) {
        tester.insert(i*25);
    }
    for (int i = 0; i < 100; ++i) {
        cout << tester.find(i*25) << endl;
    }
}