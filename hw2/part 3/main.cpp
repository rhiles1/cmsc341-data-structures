#include <iostream>
using namespace std;

int closedForm(int start, int end){
    return end - start;
}

int main() {
    {

    }
    { // 5.a
        int m = 0;
        int n = 12;
        int finalValue = 0;
        for (int i = m; i <= n; i++) {
            finalValue += 1;
        }
        cout << finalValue << endl;
    }
    { // 5.b
        cout << closedForm(0, 12) << endl;
    }
    return 0;
}
