#include <iostream>
#include <cmath>
using namespace std;
void functionOne(int n) {
    int timesRan = 0;
    int num = pow(2, n);
    while (num > n) {
        num /= 2;
        timesRan++;
    }
    cout << timesRan << endl;
}

void functionTwo(int n) {
    int timesRanInner = 0;
    int timesRanOuter = 0;

//    for (int i = 1; i < n; i += n/341) {
        for (int j = 1; j < n; j *= 341) {
            cout << "";
            int xyz =55 *33;
            timesRanInner++;
        }
//        timesRanOuter++;
//    }
    cout << timesRanInner << endl;
    cout << timesRanOuter << endl;

}


int main() {
//    {
//        int n = 5;
//        int numTrials = 5;
//        //Measuring the efficiency of insertion algorithm with system clock ticks
//        //Clock ticks are units of time of a constant but system-specific length, as those returned by function clock().
//        //Dividing a count of clock ticks by CLOCKS_PER_SEC yields the number of seconds.
//        const int a = 2;//scaling factor for input size
//        double T = 0.0;//to store running times
//        clock_t start, stop;//stores the clock ticks while running the program
//        for (int k=0;k<numTrials-1;k++)
//        {
//            start = clock();
//
//            functionOne(n);
//
//            stop = clock();
//            T = stop - start;//number of clock ticks the algorithm took
//            cout << "Copy " << n << " members took " << T << " clock ticks (" << T / CLOCKS_PER_SEC << " seconds)!" << endl;
//            n = n * a;//increase the input size by the scaling factor
//        }
//    }
    {
        int n = 10000;
        int numTrials = 5;
        //Measuring the efficiency of insertion algorithm with system clock ticks
        //Clock ticks are units of time of a constant but system-specific length, as those returned by function clock().
        //Dividing a count of clock ticks by CLOCKS_PER_SEC yields the number of seconds.
        const int a = 2;//scaling factor for input size
        double T = 0.0;//to store running times
        clock_t start, stop;//stores the clock ticks while running the program
        for (int k=0;k<numTrials-1;k++)
        {
            start = clock();

            functionTwo(n);

            stop = clock();
            T = stop - start;//number of clock ticks the algorithm took
            cout << "Copy " << n << " members took " << T << " clock ticks (" << T / CLOCKS_PER_SEC << " seconds)!" << endl;
            n = n * a;//increase the input size by the scaling factor
        }
    }


}