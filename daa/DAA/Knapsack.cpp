#include <iostream>       // Includes the input-output stream library for using cout and cin
#include <algorithm>      // Includes the algorithm library (used for sort function)
using namespace std;      // Allows direct use of standard library names without prefixing 'std::'

// Structure to store item information
struct Item {
    int weight;           // Stores the weight of the item
    int profit;           // Stores the profit/value of the item
    double ratio;         // Stores the profit-to-weight ratio (used for sorting)
};

// Comparison function to sort items by decreasing ratio
bool compare(Item a, Item b) {
    return a.ratio > b.ratio;  // Returns true if item 'a' has a higher ratio than item 'b'
}

int main() {
    int n;                     // Variable to store the number of items
    double capacity;           // Variable to store the knapsack’s total capacity

    cout << "Enter number of items: ";  // Prompt user for number of items
    cin >> n;                           // Read number of items from user input

    Item items[n];                      // Declare an array of 'Item' structures to store all items
    cout << "Enter profit and weight for each item:\n";  // Prompt for profit and weight input

    // Loop to read profit and weight of each item
    for (int i = 0; i < n; i++) {
        cin >> items[i].profit >> items[i].weight;  // Input profit and weight for item i
        // Calculate profit-to-weight ratio and store in the item
        items[i].ratio = (double)items[i].profit / items[i].weight;
    }

    cout << "Enter knapsack capacity: ";  // Prompt user for knapsack capacity
    cin >> capacity;                      // Read knapsack capacity from user input

    // Step 1: Sort items by profit/weight ratio in descending order
    sort(items, items + n, compare);  // Uses 'compare' function to sort items array

    double totalProfit = 0.0;         // Variable to store total profit gained
    double remainingCapacity = capacity;  // Tracks how much capacity is left in the knapsack

    // Display the sorted items with their profit, weight, and ratio
    cout << "\nItems considered (Profit/Weight/Ratio):\n";
    for (int i = 0; i < n; i++)
        cout << items[i].profit << "/" << items[i].weight << " == " << items[i].ratio << "\n";

    // Step 2: Pick items greedily based on ratio
    for (int i = 0; i < n; i++) {
        if (items[i].weight <= remainingCapacity) {
            // If the item can fit entirely, take the whole item
            totalProfit += items[i].profit;              // Add its full profit
            remainingCapacity -= items[i].weight;        // Reduce knapsack capacity
        } else {
            // If the item cannot fit fully, take only the fraction that fits
            totalProfit += items[i].ratio * remainingCapacity;  // Add fractional profit
            break;  // Knapsack is now full, stop considering more items
        }
    }

    // Display the total maximum profit achievable
    cout << "\nMaximum Profit: " << totalProfit << endl;

    return 0;  // End of program, return 0 to indicate successful execution
}


/*
It reads a list of items (each with a profit and weight).

It calculates the profit-to-weight ratio for each item.

It sorts items in descending order of that ratio.

It adds items to the knapsack starting from the highest ratio until the capacity is full.

If an item cannot fit entirely, it takes only the fraction that fits.

Finally, it prints the maximum profit obtained.
*/