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

    // Insert a number into the heap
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

    // Remove and print the max value
    bool removeMax() {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return false;
        }

        cout << heap[1];  // print largest

        heap[1] = heap[size--];  // move last to root
        bubbleDown(1);

        return true;
    }

    // Remove all values (largest to smallest)
    void removeAll() {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return;
        }

        while (size > 0) {
            cout << heap[1] << " ";
            removeMax();
            cout << " ";
        }
        cout << endl;
    }

    // Bubble down helper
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

    // Print heap sideways
    void printTree(int index = 1, int depth = 0) {
        if (index > size) return;

        printTree(index * 2 + 1, depth + 1);

        for (int i = 0; i < depth; i++) cout << "\t";
        cout << heap[index] << endl;

        printTree(index * 2, depth + 1);
    }
};

int main() {
    MaxHeap heap;
    int option = 0;

    while (option != 6) {
        cout << "1. Insert a number\n";
        cout << "2. Load numbers from file\n";
        cout << "3. Remove max\n";
        cout << "4. Remove all\n";
        cout << "5. Print heap\n";
        cout << "6. Quit\n";
        cin >> option;

        if (option == 1) {
            int value;
            cout << "Enter number to insert: ";
            cin >> value;
            heap.insert(value);
        }
        else if (option == 2) {
            string filename;
            cout << "Enter filename: ";
            cin >> filename;

            ifstream file(filename);
            if (!file) {
                cout << "Could not open file.\n";
            } else {
                int num;
                while (file >> num)
                    heap.insert(num);
                cout << "File loaded successfully.\n";
            }
        }
        else if (option == 3) {
            cout << "Removed max: ";
            if (heap.removeMax())
                cout << endl;
        }
        else if (option == 4) {
            cout << "Removing all (largest to smallest): ";
            heap.removeAll();
        }
        else if (option == 5) {
            cout << "\nHeap structure:\n";
            heap.printTree();
        }
        else if (option == 6) {
            cout << "Goodbye!\n";
        }
        else {
            cout << "Invalid option.\n";
        }
    }

    return 0;
}
