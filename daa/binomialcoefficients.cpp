#include <bits/stdc++.h>
using namespace std;

vector<vector<unsigned long long>> binomialTable(int n) {
    vector<vector<unsigned long long>> C(n + 1);
    for (int i = 0; i <= n; ++i) {
        C[i].assign(i + 1, 0);
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            C[i][j] = C[i-1][j-1] + C[i-1][j];
        }
    }
    return C;
}

unsigned long long binomialSingle(int n, int k) {
    if (k < 0 || k > n) return 0;
    k = min(k, n - k); // use symmetry
    vector<unsigned long long> dp(k + 1, 0);
    dp[0] = 1; // C(0,0) = 1
    for (int i = 1; i <= n; ++i) {
        // update from right to left to reuse same array
        int upper = min(i, k);
        for (int j = upper; j >= 1; --j) {
            dp[j] += dp[j-1];
        }
    }
    return dp[k];
}

int main() {
    cout << "Enter n (max row to generate Pascal's triangle): ";
    int n;
    cin>>n;

    // 1) Build full table and print
    auto table = binomialTable(n);
    cout << "\nPascal's triangle up to row " << n << ":\n";
    for (int i = 0; i <= n; ++i) {
        // pretty print center-aligned-ish
        int pad = (n - i) * 2;
        for (int p = 0; p < pad; ++p) cout << ' ';
        for (int j = 0; j <= i; ++j) {
            cout << table[i][j];
            if (j < i) cout << "   ";
        }
        cout << '\n';
    }

    // 2) Ask for single query and compute via table and via 1D DP
    cout << "\nQuery a single value C(n,k).\nEnter n k: ";
    int qn, qk;
    if (!(cin >> qn >> qk) || qn < 0 || qk < 0) {
        cerr << "Invalid input\n";
        return 1;
    }

    unsigned long long valFromTable = 0;
    if (qn <= n && qk <= qn) valFromTable = table[qn][qk];
    else {
        // if query outside built table, compute single via 1D DP
        valFromTable = binomialSingle(qn, qk);
    }

    unsigned long long valSingle = binomialSingle(qn, qk);

    cout << "C(" << qn << "," << qk << ") = " << valFromTable << " (from table or recompute)\n";
    cout << "C(" << qn << "," << qk << ") = " << valSingle << " (1D DP)\n";

    

    return 0;
}

/*
5) Binomial Coefficients using Dynamic Programming (Pascal’s triangle)

Problem: compute binomial coefficients C(n, k) for several values or entire Pascal triangle.

Algorithms

Full table: compute C(i, j) = C(i-1, j-1) + C(i-1, j) with base C(i, 0)=C(i,i)=1. Build rows 0..n.

Memory-optimized single-value: build row-by-row but keep only k+1 values in 1D DP updating from right→left to avoid overwriting values still needed.

Why it works

Follows Pascal identity and induction.

Time complexity

Building full table up to n: O(n^2).

Single C(n,k) with 1D DP: O(n * min(k, n-k)) roughly.

Space

Full: O(n^2).

1D DP: O(k).*/