#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>

using namespace std;

struct HuffmanNode {
    char data;
    int freq;
    HuffmanNode *left;
    HuffmanNode *right;

    HuffmanNode(char data, int freq) : data(data), freq(freq), left(nullptr), right(nullptr) {}
    HuffmanNode(int freq, HuffmanNode* l, HuffmanNode* r) : data('$'), freq(freq), left(l), right(r) {}
};

struct compareNodes {
    bool operator()(HuffmanNode* l, HuffmanNode* r) {
        return l->freq > r->freq;
    }
};

void printCodes(HuffmanNode* root, string code) {
    if (root == nullptr) {
        return;
    }
    if (root->data != '$') {
        cout << "'" << root->data << "' (freq " << root->freq << "): " << code << endl;
    }
    printCodes(root->left, code + "0");
    printCodes(root->right, code + "1");
}

void buildHuffmanTree(vector<char>& data, vector<int>& freq) {
    if (data.size() != freq.size()) {
        cout << "Error: Data and frequency arrays must be the same size." << endl;
        return;
    }

    priority_queue<HuffmanNode*, vector<HuffmanNode*>, compareNodes> minHeap;

    for (size_t i = 0; i < data.size(); ++i) {
        minHeap.push(new HuffmanNode(data[i], freq[i]));
    }

    while (minHeap.size() > 1) {
        HuffmanNode* left = minHeap.top();
        minHeap.pop();

        HuffmanNode* right = minHeap.top();
        minHeap.pop();

        int sumFreq = left->freq + right->freq;
        HuffmanNode* newNode = new HuffmanNode(sumFreq, left, right);

        minHeap.push(newNode);
    }

    cout << "--- Huffman Codes ---" << endl;
    printCodes(minHeap.top(), "");
}

int main() {
    vector<char> data = { 'a', 'b', 'c', 'd', 'e', 'f' };
    vector<int> freq = {  5,   9,  12,  13,  16,  45 };

    if (data.empty()) {
        cout << "No data to encode." << endl;
        return 0;
    }

    buildHuffmanTree(data, freq);

    return 0;
}



/*
This program builds a Huffman Tree for a given set of characters and their frequencies.

It inserts all characters into a min-heap based on frequency.

It repeatedly removes the two smallest-frequency nodes, merges them into a new node,
and reinserts that node until one root node remains (the Huffman Tree).

It then traverses the tree to generate Huffman codes:
moving left adds '0' and moving right adds '1'.

Finally, it prints each character with its frequency and its corresponding Huffman code.
*/
