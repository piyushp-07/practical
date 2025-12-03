#include <iostream>
using namespace std;

const int MAX  = 100;
const int COLS = 3;   // (row, col, value)

// Print sparse matrix in 3-tuple form
void display(int mat[MAX][COLS]) {
    int rows  = mat[0][0];
    int cols  = mat[0][1];
    int terms = mat[0][2];

    cout << "Row Col Val\n";
    cout << rows << "  " << cols << "  " << terms << "\n";

    for (int i = 1; i <= terms; i++) {
        cout << mat[i][0] << "  "
             << mat[i][1] << "  "
             << mat[i][2] << "\n";
    }
}

// Simple transpose (slow)
void simpleTranspose(int a[MAX][COLS], int b[MAX][COLS]) {
    int rows  = a[0][0];
    int cols  = a[0][1];
    int terms = a[0][2];

    b[0][0] = cols;
    b[0][1] = rows;
    b[0][2] = terms;

    int q = 1;

    for (int col = 0; col < cols; col++) {
        for (int i = 1; i <= terms; i++) {
            if (a[i][1] == col) {
                b[q][0] = a[i][1];  // new row
                b[q][1] = a[i][0];  // new col
                b[q][2] = a[i][2];  // same value
                q++;
            }
        }
    }
}

// Fast transpose (efficient)
void fastTranspose(int a[MAX][COLS], int b[MAX][COLS]) {
    int rows  = a[0][0];
    int cols  = a[0][1];
    int terms = a[0][2];

    b[0][0] = cols;
    b[0][1] = rows;
    b[0][2] = terms;

    int count[MAX] = {0};
    int index[MAX] = {0};

    // Count elements in each column
    for (int i = 1; i <= terms; i++)
        count[a[i][1]]++;

    // Starting index of each column in result
    index[0] = 1;
    for (int i = 1; i < cols; i++)
        index[i] = index[i - 1] + count[i - 1];

    // Place elements directly at their final position
    for (int i = 1; i <= terms; i++) {
        int col = a[i][1];
        int pos = index[col]++;

        b[pos][0] = a[i][1];
        b[pos][1] = a[i][0];
        b[pos][2] = a[i][2];
    }
}

// Add two sparse matrices A and B => C
void addSparse(int a[MAX][COLS],
               int b[MAX][COLS],
               int c[MAX][COLS]) {

    // Check dimensions
    if (a[0][0] != b[0][0] || a[0][1] != b[0][1]) {
        cout << "Matrix dimensions mismatch!\n";
        c[0][2] = 0;
        return;
    }

    c[0][0] = a[0][0];
    c[0][1] = a[0][1];

    int i = 1, j = 1, k = 1;
    int t1 = a[0][2];
    int t2 = b[0][2];

    // Merge-like traversal
    while (i <= t1 && j <= t2) {
        if (a[i][0] < b[j][0] ||
           (a[i][0] == b[j][0] && a[i][1] < b[j][1])) {

            c[k][0] = a[i][0];
            c[k][1] = a[i][1];
            c[k][2] = a[i][2];
            i++; k++;

        } else if (b[j][0] < a[i][0] ||
                  (b[j][0] == a[i][0] && b[j][1] < a[i][1])) {

            c[k][0] = b[j][0];
            c[k][1] = b[j][1];
            c[k][2] = b[j][2];
            j++; k++;

        } else {
            int sum = a[i][2] + b[j][2];
            if (sum != 0) {
                c[k][0] = a[i][0];
                c[k][1] = a[i][1];
                c[k][2] = sum;
                k++;
            }
            i++; j++;
        }
    }

    while (i <= t1) {
        c[k][0] = a[i][0];
        c[k][1] = a[i][1];
        c[k][2] = a[i][2];
        i++; k++;
    }

    while (j <= t2) {
        c[k][0] = b[j][0];
        c[k][1] = b[j][1];
        c[k][2] = b[j][2];
        j++; k++;
    }

    c[0][2] = k - 1; // number of non-zero elements
}

int main() {
    int A[MAX][COLS], B[MAX][COLS],
        ST[MAX][COLS], FT[MAX][COLS],
        C[MAX][COLS];

    // Matrix A in 3-tuple form
    A[0][0] = 4; A[0][1] = 5; A[0][2] = 3;
    A[1][0] = 0; A[1][1] = 4; A[1][2] = 5;
    A[2][0] = 1; A[2][1] = 2; A[2][2] = 8;
    A[3][0] = 3; A[3][1] = 1; A[3][2] = 6;

    cout << "Matrix A (3-tuple form):\n";
    display(A);

    simpleTranspose(A, ST);
    cout << "\nSimple Transpose of A:\n";
    display(ST);

    fastTranspose(A, FT);
    cout << "\nFast Transpose of A:\n";
    display(FT);

    // Matrix B in 3-tuple form
    B[0][0] = 4; B[0][1] = 5; B[0][2] = 3;
    B[1][0] = 0; B[1][1] = 1; B[1][2] = 4;
    B[2][0] = 1; B[2][1] = 2; B[2][2] = 2;
    B[3][0] = 3; B[3][1] = 1; B[3][2] = 3;

    cout << "\nMatrix B (3-tuple form):\n";
    display(B);

    addSparse(A, B, C);
    cout << "\nA + B (3-tuple form):\n";
    display(C);

    return 0;
}
