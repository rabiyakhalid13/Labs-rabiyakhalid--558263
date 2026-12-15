#include <iostream>
using namespace std;

// Sort column indices using insertion sort (stable: equal values keep original order)
void sortColumnOrder(int **mat, int order[], int cols, int row, bool ascending) {
    for (int i = 1; i < cols; i++) {
        int key = order[i];
        int j = i - 1;
        // Shift bigger (or smaller) elements to the right
        while (j >= 0 &&
               ((ascending  && mat[row][order[j]] > mat[row][key]) ||
                (!ascending && mat[row][order[j]] < mat[row][key]))) {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }
}

// Create a new matrix whose columns follow the sorted order
int **rebuildMatrix(int **mat, int order[], int rows, int cols) {
    int **result = new int*[rows];
    for (int i = 0; i < rows; i++) {
        result[i] = new int[cols];
        for (int j = 0; j < cols; j++) {
            result[i][j] = mat[i][order[j]];   // take the column order[j]
        }
    }
    return result;
}

void printMatrix(int **mat, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) cout << mat[i][j] << "\t";
        cout << endl;
    }
}

void freeMatrix(int **mat, int rows) {
    for (int i = 0; i < rows; i++) delete[] mat[i];
    delete[] mat;
}

int main() {
    int rows, cols;
    cout << "Enter number of rows and columns: ";
    cin >> rows >> cols;

    if (rows <= 0 || cols <= 0) {
        cout << "Invalid dimensions!" << endl;
        return 0;
    }

    // Create the 2D array dynamically
    int **mat = new int*[rows];
    for (int i = 0; i < rows; i++) mat[i] = new int[cols];

    cout << "Enter the elements (" << rows << " x " << cols << "):" << endl;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) cin >> mat[i][j];

    int row;
    cout << "Enter row index to sort by (0 to " << rows - 1 << "): ";
    cin >> row;
    if (row < 0 || row >= rows) {
        cout << "Invalid row index!" << endl;
        freeMatrix(mat, rows);
        return 0;
    }

    int choice;
    cout << "Sorting order (1 = Ascending, 2 = Descending): ";
    cin >> choice;
    if (choice != 1 && choice != 2) {
        cout << "Invalid choice!" << endl;
        freeMatrix(mat, rows);
        return 0;
    }
    bool ascending = (choice == 1);

    cout << "\nOriginal array:" << endl;
    printMatrix(mat, rows, cols);

    // Step 1: list of column indices
    int *order = new int[cols];
    for (int j = 0; j < cols; j++) order[j] = j;

    // Step 2: sort the indices by the chosen row
    sortColumnOrder(mat, order, cols, row, ascending);

    // Step 3: build the new matrix
    int **sorted = rebuildMatrix(mat, order, rows, cols);

    cout << "\nSorted array (by row " << row << ", "
         << (ascending ? "ascending" : "descending") << "):" << endl;
    printMatrix(sorted, rows, cols);

    delete[] order;
    freeMatrix(mat, rows);
    freeMatrix(sorted, rows);
    return 0;
}