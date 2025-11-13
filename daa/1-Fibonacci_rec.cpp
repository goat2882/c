#include <iostream>   // Include input/output library for cin and cout
using namespace std;

// -----------------------------------------------------------
// Global variable to count the number of function calls (steps)
// -----------------------------------------------------------
int stepCount = 0; // This will count how many times 'fibonacci()' is called

// -----------------------------------------------------------
// Recursive Fibonacci function with step counting
// -----------------------------------------------------------
int fibonacci(int n) {
    stepCount++; // Each function call counts as one step

    // Base case 1: If n == 0, Fibonacci number is 0
    if (n == 0)
        return 0;

    // Base case 2: If n == 1, Fibonacci number is 1
    else if (n == 1)
        return 1;

    // Recursive case:
    // Fibonacci(n) = Fibonacci(n-1) + Fibonacci(n-2)
    // The function calls itself twice for each non-base case
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}

// -----------------------------------------------------------
// Main function
// -----------------------------------------------------------
int main() {
    int n; // number of terms in the Fibonacci sequence

    cout << "Enter the number of terms: ";
    cin >> n; // Read the user's input

    cout << "Fibonacci Series: ";

    // Print Fibonacci series up to n terms
    for (int i = 0; i < n; i++) {
        cout << fibonacci(i) << " ";  // Call fibonacci() for each term
    }

    // Print total number of recursive calls made
    cout << "\nTotal Step Count: " << stepCount << endl;

    return 0; // End program
}
