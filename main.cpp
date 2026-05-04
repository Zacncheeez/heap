#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class MaxHeap {
private:
    int heap[101];   // index 1–100
    int size;

public:
    MaxHeap() : size(0) {}

    void insert(int value) {
        if (size >= 100) {
            cout << "Heap is full.\n";
            return;
        }

        heap[++size] = value;
        int index = size;

        // Bubble up
        while (index > 1 && heap[index] > heap[index / 2]) {
            swap(heap[index], heap[index / 2]);
            index /= 2;
        }
    }

    bool removeMax() {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return false;
        }

        cout << heap[1] << " ";  // output largest

        heap[1] = heap[size--];  // move last to root
        bubbleDown(1);

        return true;
    }

    void removeAll() {
        while (size > 0)
            removeMax();
        cout << endl;
    }

    void bubbleDown(int index) {
        while (index * 2 <= size) {
            int left = index * 2;
            int right = index * 2 + 1;
            int largerChild = left;

            if (right <= size && heap[right] > heap[left])
                largerChild = right;

            if (heap[index] < heap[largerChild]) {
                swap(heap[index], heap[largerChild]);
                index = largerChild;
            } else {
                break;
            }
        }
    }

    void printTree(int index = 1, int depth = 0) {
        if (index > size) return;

        // Right child first
        printTree(index * 2 + 1, depth + 1);

        // Print current node
        for (int i = 0; i < depth; i++) cout << "\t";
        cout << heap[index] << endl;

        // Left child
        printTree(index * 2, depth + 1);
    }
};

int main() {
    MaxHeap heap;
    string choice;

    cout << "Enter 'file' to load numbers from a file, or 'manual' to type numbers: ";
    cin >> choice;

    if (choice == "file") {
        string filename;
        cout << "Enter filename: ";
        cin >> filename;

        ifstream file(filename);
        int num;
        while (file >> num)
            heap.insert(num);

    } else {
        cout << "Enter numbers (end with -1): ";
        int num;
        while (cin >> num && num != -1)
            heap.insert(num);
    }

    cout << "\nHeap structure:\n";
    heap.printTree();

    cout << "\nRemoving all values (largest to smallest):\n";
    heap.removeAll();

    return 0;
}
