#include <iostream>
using namespace std;

int main() {
    int n, stepCount = 0;
    cout << "Enter the number of terms: ";
    cin >> n;

    int a = 0, b = 1, c;
    cout << "Fibonacci Series: ";

    for (int i = 0; i < n; i++) {
        stepCount++; // counting one step per iteration
        cout << a << " ";
        c = a + b;
        a = b;
        b = c;
    }

    cout << "\nTotal Step Count: " << stepCount << endl;
    return 0;
}
