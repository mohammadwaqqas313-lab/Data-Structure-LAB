
#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

class Medicine {
public:
    string name;
    int id;
    int expiry;   // YYYYMMDD
    Medicine *left, *right;
    Medicine(string n, int i, int e) : name(n), id(i), expiry(e), left(NULL), right(NULL) {}
};

class MinHeap {
    Medicine* root;
    int size;

    vector<Medicine*> getPath(int pos) {
        vector<int> bits;
        for (int p = pos; p > 1; p /= 2) bits.push_back(p % 2);
        vector<Medicine*> path;
        Medicine* cur = root;
        path.push_back(cur);
        for (int i = (int)bits.size() - 1; i >= 0; i--) {
            cur = bits[i] == 0 ? cur->left : cur->right;
            path.push_back(cur);
        }
        return path;
    }

    void swapData(Medicine* a, Medicine* b) {
        swap(a->name, b->name);
        swap(a->id, b->id);
        swap(a->expiry, b->expiry);
    }

    // Heapify Up: swap with parent while child < parent
    void heapifyUp(vector<Medicine*>& path) {
        for (int i = (int)path.size() - 1; i > 0; i--) {
            if (path[i]->expiry < path[i - 1]->expiry) swapData(path[i], path[i - 1]);
            else break;
        }
    }

    // Heapify Down: swap with smaller child while larger than it
    void heapifyDown(Medicine* node) {
        while (node) {
            Medicine* smallest = node;
            if (node->left && node->left->expiry < smallest->expiry) smallest = node->left;
            if (node->right && node->right->expiry < smallest->expiry) smallest = node->right;
            if (smallest == node) break;
            swapData(node, smallest);
            node = smallest;
        }
    }

public:
    MinHeap() : root(NULL), size(0) {}

    void insert(string name, int id, int expiry) {
        Medicine* node = new Medicine(name, id, expiry);
        size++;
        if (size == 1) { root = node; return; }
        vector<Medicine*> path = getPath(size / 2);
        Medicine* parent = path.back();
        if (!parent->left) parent->left = node; else parent->right = node;
        path.push_back(node);
        heapifyUp(path);
    }

    void showNearestExpiry() {
        if (!root) { cout << "No medicines in store.\n"; return; }
        cout << "Nearest expiry: " << root->name << " (ID " << root->id
             << ", Expiry " << root->expiry << ")\n";
    }

    bool deleteNearestExpiry() {
        if (!root) { cout << "No medicines in store.\n"; return false; }
        cout << "Deleted: " << root->name << " (ID " << root->id
             << ", Expiry " << root->expiry << ")\n";
        if (size == 1) { delete root; root = NULL; size = 0; return true; }
        vector<Medicine*> path = getPath(size);
        Medicine* last = path.back();
        Medicine* parent = path[path.size() - 2];
        root->name = last->name; root->id = last->id; root->expiry = last->expiry;
        if (parent->right == last) parent->right = NULL; else parent->left = NULL;
        delete last;
        size--;
        heapifyDown(root);
        return true;
    }

    void levelOrder() {
        if (!root) { cout << "No medicines in store.\n"; return; }
        queue<Medicine*> q;
        q.push(root);
        int level = 0;
        while (!q.empty()) {
            int n = q.size();
            cout << "Level " << level++ << ": ";
            while (n--) {
                Medicine* cur = q.front(); q.pop();
                cout << "[" << cur->name << ", ID " << cur->id << ", " << cur->expiry << "] ";
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
            cout << "\n";
        }
    }
};

int main() {
    MinHeap heap;
    cout << "===== Hospital Medicine Expiry Management (Min Heap) =====\n\n";

    heap.insert("Panadol", 301, 20270315);
    heap.insert("Augmentin", 302, 20261120);
    heap.insert("Brufen", 303, 20280710);
    heap.insert("Flagyl", 304, 20261205);
    heap.insert("Disprin", 305, 20270901);
    heap.insert("Amoxil", 306, 20260930);
    heap.insert("Calpol", 307, 20270101);

    cout << "Heap after insertions (Level Order):\n";
    heap.levelOrder();

    cout << "\n";
    heap.showNearestExpiry();

    cout << "\nDeleting medicine with nearest expiry date...\n";
    heap.deleteNearestExpiry();

    cout << "\nUpdated Heap after Heapify Down (Level Order):\n";
    heap.levelOrder();
    return 0;
}
