#include <iostream>

template<class K, class V>
class Hashtable;

template<class K, class V>
class Node {
public:
    Node(K mKey, V mValue) : m_key(mKey), m_value(mValue) {
        m_next = nullptr;
    }

private:
    friend Hashtable<K, V>;
    K m_key;
    V m_value;
    Node<K, V> *m_next;
};

template<class K, class V>
class Hashtable {
public:
    //Implement a constructor (the signature is tricky!)
    Hashtable<K, V>(int (*f)(int)) {
        hash = f;
        m_size = 0;
        m_table = new Node<K, V> *[m_capacity]{nullptr};
    }

    ~Hashtable() {
        // Implement me!
        for (int i = 0; i < m_capacity; ++i) {
            Node<K, V> *currNode = m_table[i];
            Node<K, V> *next = currNode;
            while (currNode != nullptr) {
                next = currNode->m_next;
                delete currNode;
                currNode = next;
            }
        }

        delete[] m_table;
    }

    void rehash() {
        // NOTE:  This is memory inefficient so that I don't give away put()
        // fill a temp array with all the nodes in the hash table
        Node<K, V> **tempArray = new Node<K, V> *[m_size]{nullptr};
        int tempArraySize = 0;
        for (int i = 0; i < m_capacity; ++i) {
            auto curr = m_table[i];
            while (curr) {
                tempArray[tempArraySize] = curr;
                tempArraySize++;
                curr = curr->m_next;
            }
        }
        // Delete the old table
        delete[] m_table;
        // we should be finding the next higher prime, but let's keep things simple for the hw, right?
        m_capacity *= 2;
        m_size = 0;
        m_table = new Node<K, V> *[m_capacity]{nullptr};

        // put() the new nodes back in -- this won't trigger another rehash because we've doubled the capacity
        // and reset the size
        for (int i = 0; i < tempArraySize; ++i) {
            put(tempArray[i]->m_key, tempArray[i]->m_value);
        }
        // a new array has been allocated, so we can delete the entire temp array
        for (int i = 0; i < tempArraySize; ++i) {
            delete tempArray[i];
        }
        delete[] tempArray;
    }

    void put(K key, V value) {
        // Implement me!
        int index = hash(key) % m_capacity;

        Node<K, V> *currNode = m_table[index];
        if (currNode == nullptr) {
            m_table[index] = new Node<K, V>(key, value);
        } else {
            while (currNode->m_next != nullptr) {
                currNode = currNode->m_next;
            }
            currNode->m_next = new Node<K, V>(key, value);
        }
        m_size++;

        if (((float) m_size / m_capacity) > 0.9) {
            rehash();
        }
    }

    V get(K key) {
        // Implement me!
        int index = hash(key) % m_capacity;
        Node<K, V> *currNode = m_table[index];
        while (currNode->m_key != key) {
            currNode = currNode->m_next;
            if (currNode == nullptr)
                throw std::overflow_error("Key doesn't exist!");
        }
        return currNode->m_value;
    }

private:
    int (*hash)(K key);

    int m_size;
    int m_capacity = 11;
    Node<K, V> **m_table;
};


int hash(int key) {
    return std::abs(key * 198172343 + 23423452);
}

int main() {
    Hashtable<int, int> map(hash);
    for (int i = 0; i < 100; ++i) {
        map.put(i, 100 - i);
    }
    // should print 100 to 1
    for (int i = 0; i < 100; ++i) {
        std::cout << map.get(i) << std::endl;
    }
    return 0;
}