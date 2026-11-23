
#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

class Student {
public:
    string name;
    int roll;
    float marks;
    Student *left, *right;
    Student(string n, int r, float m) : name(n), roll(r), marks(m), left(NULL), right(NULL) {}
};

class MaxHeap {
    Student* root;
    int size;
    vector<Student*> getPath(int pos) {
        vector<int> bits;
        for (int p = pos; p > 1; p /= 2) bits.push_back(p % 2); // 0 = left, 1 = right
        vector<Student*> path;
        Student* cur = root;
        path.push_back(cur);
        for (int i = (int)bits.size() - 1; i >= 0; i--) {
            cur = bits[i] == 0 ? cur->left : cur->right;
            path.push_back(cur);
        }
        return path;
    }

    void swapData(Student* a, Student* b) {
        swap(a->name, b->name);
        swap(a->roll, b->roll);
        swap(a->marks, b->marks);
    }

    void heapifyUp(vector<Student*>& path) {
        for (int i = (int)path.size() - 1; i > 0; i--) {
            if (path[i]->marks > path[i - 1]->marks) swapData(path[i], path[i - 1]);
            else break;
        }
    }

    void heapifyDown(Student* node) {
        while (node) {
            Student* largest = node;
            if (node->left && node->left->marks > largest->marks) largest = node->left;
            if (node->right && node->right->marks > largest->marks) largest = node->right;
            if (largest == node) break;
            swapData(node, largest);
            node = largest;
        }
    }

public:
    MaxHeap() : root(NULL), size(0) {}

    void insert(string name, int roll, float marks) {
        Student* node = new Student(name, roll, marks);
        size++;
        if (size == 1) { root = node; return; }
        vector<Student*> path = getPath(size / 2); // path to parent
        Student* parent = path.back();
        if (!parent->left) parent->left = node; else parent->right = node;
        path.push_back(node);
        heapifyUp(path);
    }

    bool deleteMax() {
        if (!root) { cout << "Heap is empty!\n"; return false; }
        cout << "Deleted: " << root->name << " (Roll " << root->roll << ", Marks " << root->marks << ")\n";
        if (size == 1) { delete root; root = NULL; size = 0; return true; }
        vector<Student*> path = getPath(size);
        Student* last = path.back();
        Student* parent = path[path.size() - 2];
        // Move last node's data to the root
        root->name = last->name; root->roll = last->roll; root->marks = last->marks;
        if (parent->right == last) parent->right = NULL; else parent->left = NULL;
        delete last;
        size--;
        heapifyDown(root);
        return true;
    }

    void levelOrder() {
        if (!root) { cout << "Heap is empty!\n"; return; }
        queue<Student*> q;
        q.push(root);
        int level = 0;
        while (!q.empty()) {
            int n = q.size();
            cout << "Level " << level++ << ": ";
            while (n--) {
                Student* cur = q.front(); q.pop();
                cout << "[" << cur->name << ", Roll " << cur->roll << ", " << cur->marks << "] ";
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
            cout << "\n";
        }
    }
};

int main() {
    MaxHeap heap;
    cout << "===== University Student Merit Ranking (Max Heap) =====\n\n";

    heap.insert("Ali", 101, 78.5);
    heap.insert("Sara", 102, 91.0);
    heap.insert("Ahmed", 103, 85.0);
    heap.insert("Fatima", 104, 95.5);
    heap.insert("Usman", 105, 67.0);
    heap.insert("Ayesha", 106, 88.0);
    heap.insert("Hassan", 107, 72.0);

    cout << "Heap after insertions (Level Order):\n";
    heap.levelOrder();

    cout << "\nDeleting student with highest marks...\n";
    heap.deleteMax();

    cout << "\nUpdated Heap after Heapify Down (Level Order):\n";
    heap.levelOrder();
    return 0;
}
