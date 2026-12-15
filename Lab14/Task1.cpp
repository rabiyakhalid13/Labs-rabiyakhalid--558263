#include <iostream>
using namespace std;

// Swap two integers
void swapValues(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// Heapify-down: fix the subtree whose root is index i.
// isMin == true  -> Min-Heap (parent <= children)
// isMin == false -> Max-Heap (parent >= children)
void heapify(int arr[], int n, int i, bool isMin) {
    while (true) {
        int left = 2 * i + 1;    // left child index
        int right = 2 * i + 2;   // right child index
        int target = i;          // index that should be the parent

        if (isMin) {
            // Min-Heap: the smallest of (parent, left, right) must be on top
            if (left < n && arr[left] < arr[target])   target = left;
            if (right < n && arr[right] < arr[target]) target = right;
        } else {
            // Max-Heap: the largest of (parent, left, right) must be on top
            if (left < n && arr[left] > arr[target])   target = left;
            if (right < n && arr[right] > arr[target]) target = right;
        }

        if (target == i) break;          // already in correct place, stop

        swapValues(arr[i], arr[target]); // move the better value up
        i = target;                      // continue going down
    }
}

// Build the heap: start from last non-leaf node (n/2 - 1) and go up to the root (0)
void buildHeap(int arr[], int n, bool isMin) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i, isMin);
    }
}

// Print the array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

// Check that the array really is a heap (used to verify our answer)
bool isHeap(int arr[], int n, bool isMin) {
    for (int i = 1; i < n; i++) {
        int parent = (i - 1) / 2;
        if (isMin && arr[parent] > arr[i]) return false;
        if (!isMin && arr[parent] < arr[i]) return false;
    }
    return true;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid size!" << endl;
        return 0;
    }

    int *arr = new int[n];
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    int choice;
    cout << "Choose heap type (1 = Min-Heap, 2 = Max-Heap): ";
    cin >> choice;

    if (choice != 1 && choice != 2) {
        cout << "Invalid choice!" << endl;
        delete[] arr;
        return 0;
    }

    bool isMin = (choice == 1);

    cout << "Original array: ";
    printArray(arr, n);

    buildHeap(arr, n, isMin);

    cout << (isMin ? "Min-Heap: " : "Max-Heap: ");
    printArray(arr, n);
    cout << "Heap property valid? " << (isHeap(arr, n, isMin) ? "Yes" : "No") << endl;

    delete[] arr;
    return 0;
}