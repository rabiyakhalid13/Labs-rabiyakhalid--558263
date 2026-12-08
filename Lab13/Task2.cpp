#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_STUDENTS = 100;

struct Student {
    string name;
    int marks;
};

struct SortStats {
    string algorithm;
    long long comparisons = 0;
    long long swaps = 0;
};

void swapStudents(Student &a, Student &b) {
    Student temp = a;
    a = b;
    b = temp;
}

void copyArray(const Student src[], Student dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = src[i];
}

void displayList(const Student arr[], int n) {
    cout << "  " << left << setw(6) << "Rank" << setw(15) << "Name" << "Marks\n";
    cout << "  " << string(30, '-') << "\n";
    for (int i = 0; i < n; i++)
        cout << "  " << left << setw(6) << i + 1 << setw(15) << arr[i].name << arr[i].marks << "\n";
}

// ---------- Bubble Sort (descending) ----------
// Repeatedly compare neighbours; push the smallest marks towards the end.
SortStats bubbleSort(Student arr[], int n) {
    SortStats s; s.algorithm = "Bubble Sort";
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;                         // optimisation: stop if already sorted
        for (int j = 0; j < n - 1 - pass; j++) {
            s.comparisons++;
            if (arr[j].marks < arr[j + 1].marks) {    // wrong order for descending
                swapStudents(arr[j], arr[j + 1]);
                s.swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return s;
}

// ---------- Selection Sort (descending) ----------
// Find the maximum in the unsorted part and place it at position i.
SortStats selectionSort(Student arr[], int n) {
    SortStats s; s.algorithm = "Selection Sort";
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            s.comparisons++;
            if (arr[j].marks > arr[maxIdx].marks)
                maxIdx = j;
        }
        if (maxIdx != i) {                            // swap only when needed
            swapStudents(arr[i], arr[maxIdx]);
            s.swaps++;
        }
    }
    return s;
}

// ---------- Insertion Sort (descending) ----------
// Take arr[i] and move it left (adjacent swaps) until it reaches its correct place.
SortStats insertionSort(Student arr[], int n) {
    SortStats s; s.algorithm = "Insertion Sort";
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0) {
            s.comparisons++;
            if (arr[j].marks > arr[j - 1].marks) {    // bigger marks should come first
                swapStudents(arr[j], arr[j - 1]);
                s.swaps++;
                j--;
            } else {
                break;                                // already in correct place
            }
        }
    }
    return s;
}

void printResult(const Student arr[], int n, const SortStats &s) {
    cout << "\n=== " << s.algorithm << " (Descending order of marks) ===\n";
    displayList(arr, n);
    cout << "  Total comparisons: " << s.comparisons << "\n";
    cout << "  Total swaps      : " << s.swaps << "\n";
}

int main() {
    Student original[MAX_STUDENTS];
    int n = 0;

    cout << "=== Task 2: Student Result Processing and Sorting ===\n";
    cout << "1. Use sample data (10 students)\n2. Enter my own data\nChoice: ";
    int choice;
    cin >> choice;

    if (choice == 2) {
        cout << "How many students (max " << MAX_STUDENTS << ")? ";
        cin >> n;
        if (n < 1 || n > MAX_STUDENTS) {
            cout << "Invalid number of students.\n";
            return 1;
        }
        cout << "Enter name (no spaces) and marks for each student:\n";
        for (int i = 0; i < n; i++) {
            cout << "  Student " << i + 1 << ": ";
            cin >> original[i].name >> original[i].marks;
        }
    } else {
        Student sample[] = {
            {"Ali", 72},  {"Sara", 91}, {"Usman", 65}, {"Hina", 88}, {"Bilal", 54},
            {"Ayesha", 79}, {"Hamza", 95}, {"Zainab", 60}, {"Omar", 83}, {"Fatima", 70}
        };
        n = 10;
        for (int i = 0; i < n; i++) original[i] = sample[i];
    }

    // Step 2: original list
    cout << "\n=== Original (Unsorted) List ===\n";
    displayList(original, n);

    // Step 3: three independent copies
    Student bubbleArr[MAX_STUDENTS], selectionArr[MAX_STUDENTS], insertionArr[MAX_STUDENTS];
    copyArray(original, bubbleArr, n);
    copyArray(original, selectionArr, n);
    copyArray(original, insertionArr, n);

    // Step 4: sort + display
    SortStats bubble    = bubbleSort(bubbleArr, n);
    SortStats selection = selectionSort(selectionArr, n);
    SortStats insertion = insertionSort(insertionArr, n);

    printResult(bubbleArr, n, bubble);
    printResult(selectionArr, n, selection);
    printResult(insertionArr, n, insertion);

    // Step 5: summary table
    cout << "\n=== Summary ===\n";
    cout << "  " << left << setw(18) << "Algorithm" << setw(14) << "Comparisons" << "Swaps\n";
    cout << "  " << string(38, '-') << "\n";
    SortStats all[3] = {bubble, selection, insertion};
    for (int i = 0; i < 3; i++)
        cout << "  " << left << setw(18) << all[i].algorithm
             << setw(14) << all[i].comparisons << all[i].swaps << "\n";

    // find least swaps and most comparisons from the actual counts
    int minSwapIdx = 0, maxCmpIdx = 0;
    for (int i = 1; i < 3; i++) {
        if (all[i].swaps < all[minSwapIdx].swaps) minSwapIdx = i;
        if (all[i].comparisons > all[maxCmpIdx].comparisons) maxCmpIdx = i;
    }

    cout << "\n=== Conclusion ===\n";
    cout << "1. Least swaps        : " << all[minSwapIdx].algorithm << " ("
         << all[minSwapIdx].swaps << " swaps).\n"
         << "   In general Selection Sort makes at most N-1 swaps (one per pass), while Bubble\n"
         << "   and Insertion swap once per inversion (up to N(N-1)/2 in the worst case).\n";
    cout << "2. Most comparisons   : " << all[maxCmpIdx].algorithm << " ("
         << all[maxCmpIdx].comparisons << " comparisons).\n"
         << "   In general Selection Sort always makes N(N-1)/2 comparisons whatever the input\n"
         << "   order, while Bubble (early exit) and Insertion can finish early on nearly sorted data.\n";
    cout << "3. Best for small N   : Insertion Sort. It is simple, stable, works in place,\n"
         << "   is adaptive (fast on nearly sorted data, O(N) best case) and has low overhead.\n"
         << "   Selection Sort is also fine if swaps are expensive (e.g. large records).\n"
         << "   All three are O(N^2) in the worst case, so none is suitable for large N\n"
         << "   (use Merge Sort / Quick Sort instead).\n";
    return 0;
}