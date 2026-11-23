
#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

class Patient {
public:
    string name;
    int id;
    int priority;   
    Patient *left, *right;
    Patient(string n, int i, int p) : name(n), id(i), priority(p), left(NULL), right(NULL) {}
};

class MaxHeap {
    Patient* root;
    int size;

    vector<Patient*> getPath(int pos) {
        vector<int> bits;
        for (int p = pos; p > 1; p /= 2) bits.push_back(p % 2);
        vector<Patient*> path;
        Patient* cur = root;
        path.push_back(cur);
        for (int i = (int)bits.size() - 1; i >= 0; i--) {
            cur = bits[i] == 0 ? cur->left : cur->right;
            path.push_back(cur);
        }
        return path;
    }

    void swapData(Patient* a, Patient* b) {
        swap(a->name, b->name);
        swap(a->id, b->id);
        swap(a->priority, b->priority);
    }

    void heapifyUp(vector<Patient*>& path) {
        for (int i = (int)path.size() - 1; i > 0; i--) {
            if (path[i]->priority > path[i - 1]->priority) swapData(path[i], path[i - 1]);
            else break;
        }
    }

    void heapifyDown(Patient* node) {
        while (node) {
            Patient* largest = node;
            if (node->left && node->left->priority > largest->priority) largest = node->left;
            if (node->right && node->right->priority > largest->priority) largest = node->right;
            if (largest == node) break;
            swapData(node, largest);
            node = largest;
        }
    }

public:
    MaxHeap() : root(NULL), size(0) {}

    void insert(string name, int id, int priority) {
        Patient* node = new Patient(name, id, priority);
        size++;
        if (size == 1) { root = node; return; }
        vector<Patient*> path = getPath(size / 2);
        Patient* parent = path.back();
        if (!parent->left) parent->left = node; else parent->right = node;
        path.push_back(node);
        heapifyUp(path);
    }

    void showHighestPriority() {
        if (!root) { cout << "No patients waiting.\n"; return; }
        cout << "Highest priority patient: " << root->name << " (ID " << root->id
             << ", Priority " << root->priority << ")\n";
    }

    bool treatPatient() {
        if (!root) { cout << "No patients waiting.\n"; return false; }
        cout << "Treated & removed: " << root->name << " (ID " << root->id
             << ", Priority " << root->priority << ")\n";
        if (size == 1) { delete root; root = NULL; size = 0; return true; }
        vector<Patient*> path = getPath(size);
        Patient* last = path.back();
        Patient* parent = path[path.size() - 2];
        root->name = last->name; root->id = last->id; root->priority = last->priority;
        if (parent->right == last) parent->right = NULL; else parent->left = NULL;
        delete last;
        size--;
        heapifyDown(root);
        return true;
    }

    void levelOrder() {
        if (!root) { cout << "No patients waiting.\n"; return; }
        queue<Patient*> q;
        q.push(root);
        int level = 0;
        while (!q.empty()) {
            int n = q.size();
            cout << "Level " << level++ << ": ";
            while (n--) {
                Patient* cur = q.front(); q.pop();
                cout << "[" << cur->name << ", ID " << cur->id << ", P" << cur->priority << "] ";
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
            cout << "\n";
        }
    }
};

int main() {
    MaxHeap heap;
    cout << "===== Hospital Emergency Management System (Max Heap) =====\n\n";

    heap.insert("Bilal", 201, 3);
    heap.insert("Zainab", 202, 9);
    heap.insert("Hamza", 203, 5);
    heap.insert("Maryam", 204, 10);
    heap.insert("Omar", 205, 2);
    heap.insert("Khadija", 206, 7);
    heap.insert("Talha", 207, 6);

    cout << "All patients (Level Order):\n";
    heap.levelOrder();

    cout << "\n";
    heap.showHighestPriority();

    cout << "\nTreating the patient...\n";
    heap.treatPatient();

    cout << "\nHeap after Heapify Down (Level Order):\n";
    heap.levelOrder();

    cout << "\nNext patient who needs treatment:\n";
    heap.showHighestPriority();
    return 0;
}
