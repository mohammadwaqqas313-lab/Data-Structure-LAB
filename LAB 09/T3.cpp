
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class Order {
public:
    int id;
    string customer;
    double amount;
    Order *left, *right;
    Order(int i, string c, double a) : id(i), customer(c), amount(a), left(NULL), right(NULL) {}
};

class MaxHeap {
    Order* root;
    int size;

    vector<Order*> getPath(int pos) {
        vector<int> bits;
        for (int p = pos; p > 1; p /= 2) bits.push_back(p % 2);
        vector<Order*> path;
        Order* cur = root;
        path.push_back(cur);
        for (int i = (int)bits.size() - 1; i >= 0; i--) {
            cur = bits[i] == 0 ? cur->left : cur->right;
            path.push_back(cur);
        }
        return path;
    }

    void swapData(Order* a, Order* b) {
        swap(a->id, b->id);
        swap(a->customer, b->customer);
        swap(a->amount, b->amount);
    }

    void heapifyUp(vector<Order*>& path) {
        for (int i = (int)path.size() - 1; i > 0; i--) {
            if (path[i]->amount > path[i - 1]->amount) swapData(path[i], path[i - 1]);
            else break;
        }
    }

    void heapifyDown(Order* node) {
        while (node) {
            Order* largest = node;
            if (node->left && node->left->amount > largest->amount) largest = node->left;
            if (node->right && node->right->amount > largest->amount) largest = node->right;
            if (largest == node) break;
            swapData(node, largest);
            node = largest;
        }
    }

public:
    MaxHeap() : root(NULL), size(0) {}

    bool empty() { return size == 0; }

    void insert(int id, string customer, double amount) {
        Order* node = new Order(id, customer, amount);
        size++;
        if (size == 1) { root = node; return; }
        vector<Order*> path = getPath(size / 2);
        Order* parent = path.back();
        if (!parent->left) parent->left = node; else parent->right = node;
        path.push_back(node);
        heapifyUp(path);
    }
    double deleteRoot() {
        double maxAmount = root->amount;
        if (size == 1) { delete root; root = NULL; size = 0; return maxAmount; }
        vector<Order*> path = getPath(size);
        Order* last = path.back();
        Order* parent = path[path.size() - 2];
        root->id = last->id; root->customer = last->customer; root->amount = last->amount;
        if (parent->right == last) parent->right = NULL; else parent->left = NULL;
        delete last;
        size--;
        heapifyDown(root);
        return maxAmount;
    }

    void levelOrder() {
        if (!root) { cout << "Heap is empty!\n"; return; }
        queue<Order*> q;
        q.push(root);
        int level = 0;
        while (!q.empty()) {
            int n = q.size();
            cout << "Level " << level++ << ": ";
            while (n--) {
                Order* cur = q.front(); q.pop();
                cout << "[Order " << cur->id << ", " << cur->customer << ", " << cur->amount << "] ";
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
            cout << "\n";
        }
    }
    vector<double> heapSort() {
        vector<double> deleted;
        while (!empty()) deleted.push_back(deleteRoot()); // descending order
        reverse(deleted.begin(), deleted.end());          // ascending order
        return deleted;
    }
};

int main() {
    MaxHeap heap;
    cout << "===== Online Shopping Order Sorting (Heap Sort) =====\n\n";

    heap.insert(1001, "Ali", 2500.50);
    heap.insert(1002, "Sara", 899.99);
    heap.insert(1003, "Ahmed", 15000.00);
    heap.insert(1004, "Fatima", 450.00);
    heap.insert(1005, "Usman", 7200.75);
    heap.insert(1006, "Ayesha", 3100.00);
    heap.insert(1007, "Hassan", 12000.25);

    cout << "Max Heap after insertions (Level Order):\n";
    heap.levelOrder();

    vector<double> sorted = heap.heapSort();

    cout << "\nOrder amounts in ascending order (smallest to largest):\n";
    for (size_t i = 0; i < sorted.size(); i++) {
        cout << sorted[i];
        if (i + 1 < sorted.size()) cout << " -> ";
    }
    cout << "\n";
    return 0;
}
