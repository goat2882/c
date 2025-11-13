#include <iostream>
using namespace std;

// Recursive Fibonacci with step count
int fibRecursive(int n, int &steps) {
    steps++;  // count every function call
    if (n <= 1)
        return n;
    return fibRecursive(n - 1, steps) + fibRecursive(n - 2, steps);
}

// Iterative Fibonacci with step count
int fibIterative(int n, int &steps) {
    steps = 0;
    if (n <= 1) {
        steps++;
        return n;
    }
    int a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        steps++;
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    int n;
    cout << "Enter n: ";
    cin >> n;

    int stepsRec = 0, stepsIter = 0;

    int fibRec = fibRecursive(n, stepsRec);
    int fibIter = fibIterative(n, stepsIter);

    cout << "\nRecursive Fibonacci of " << n << " = " << fibRec;
    cout << "\nSteps (Recursive): " << stepsRec;

    cout << "\n\nIterative Fibonacci of " << n << " = " << fibIter;
    cout << "\nSteps (Iterative): " << stepsIter << endl;

    return 0;
}

/*
1) Fibonacci (recursive vs iterative)

Problem: compute the n-th Fibonacci number and count computation steps.

Algorithms in code

Recursive version: fibRecursive(n) implements the textbook recurrence F(n)=F(n-1)+F(n-2) with base cases F(0)=0, F(1)=1. Each function call increments a step counter.

Iterative version: fibIterative(n) computes Fibonacci by a simple loop keeping two running values a and b, counting each loop iteration as a step.

Why they work

Recurrence is implemented directly — correctness by induction: base cases correct, and if F(k-1) and F(k-2) correct then their sum is F(k).

Iterative method simulates the same recurrence via iteration. It is equivalent to dynamic programming with constant space.

Time complexity

Recursive naive: T(n) ≈ T(n-1)+T(n-2)+O(1) → exponential O(ϕ^n) (where ϕ ≈ 1.618). Steps count grows exponentially.

Iterative: O(n) time — linear.

Space complexity

Recursive: O(n) call-stack in worst-case (depth n).

Iterative: O(1) extra space*/