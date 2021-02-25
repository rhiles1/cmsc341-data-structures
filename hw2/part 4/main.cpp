#include <iostream>
using namespace std;

// worst runtime is O(n)
pair<int, int> findTwoIntstThatMakeSum(int A[], int size, int target, int left, int right, int counter) {
    if (right < 0 || left >= size){
        throw out_of_range("No such pair exists");
    }
    counter++;

    if (A[left] + A[right] == target && right != left){
        pair<int, int> toReturn;
        toReturn.first = A[left];
        toReturn.second = A[right];
        cout << counter << endl;
        return toReturn;
    }
    else if(A[left] + A[right] < target){
        findTwoIntstThatMakeSum(A, size, target, left + 1, right, counter);
    }
    else{
        findTwoIntstThatMakeSum(A, size, target, left, right - 1, counter);
    }
}

int main() {
    try{
        {
            int const arraySize = 6;
            int A [arraySize] = {1,2,3,4,5,6};
            int target = 7;
            pair<int, int> Result = findTwoIntstThatMakeSum(A, arraySize, target, 0, arraySize-1, 1);
            cout << Result.first << " " << Result.second << endl;
        }
        {
            int const arraySize = 10;
            int A [arraySize] = {1,4,7,9,11,33,55,66,888,1000};
            int target = 44;
            pair<int, int> Result = findTwoIntstThatMakeSum(A, arraySize, target, 0, arraySize-1, 1);
            cout << Result.first << " " << Result.second << endl;
        }

    } catch (exception e) {
        cout << e.what() << endl;
    }


    return 0;
}
