#include <iostream>
using namespace std;

// Display polynomial given coefficient and exponent arrays
void display(int coeff[], int exp[], int n) {
    for (int i = 0; i < n; i++) {
        cout << coeff[i] << "x^" << exp[i];
        if (i != n - 1) cout << " + ";
    }
    cout << endl;
}

// Add two polynomials A and B → C
void addPoly(int coeff1[], int exp1[], int n1,
             int coeff2[], int exp2[], int n2,
             int coeff3[], int exp3[], int &n3) {

    int i = 0, j = 0;
    n3 = 0;

    while (i < n1 && j < n2) {
        if (exp1[i] == exp2[j]) {
            coeff3[n3] = coeff1[i] + coeff2[j];
            exp3[n3]   = exp1[i];
            i++; j++; n3++;
        } else if (exp1[i] > exp2[j]) {
            coeff3[n3] = coeff1[i];
            exp3[n3]   = exp1[i];
            i++; n3++;
        } else {
            coeff3[n3] = coeff2[j];
            exp3[n3]   = exp2[j];
            j++; n3++;
        }
    }

    while (i < n1) {
        coeff3[n3] = coeff1[i];
        exp3[n3]   = exp1[i];
        i++; n3++;
    }

    while (j < n2) {
        coeff3[n3] = coeff2[j];
        exp3[n3]   = exp2[j];
        j++; n3++;
    }
}

// Multiply two polynomials A and B → C
void multiplyPoly(int coeff1[], int exp1[], int n1,
                  int coeff2[], int exp2[], int n2,
                  int coeff3[], int exp3[], int &n3) {

    n3 = 0;

    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n2; j++) {
            int coeff = coeff1[i] * coeff2[j];
            int exp   = exp1[i] + exp2[j];

            bool found = false;
            for (int k = 0; k < n3; k++) {
                if (exp3[k] == exp) {   // same exponent already in result
                    coeff3[k] += coeff;
                    found = true;
                    break;
                }
            }

            if (!found) {              // new exponent
                coeff3[n3] = coeff;
                exp3[n3]   = exp;
                n3++;
            }
        }
    }
}

int main() {
    // Polynomial A = 5x^3 + 2x^1 + 7
    int coeff1[] = {5, 2, 7};
    int exp1[]   = {3, 1, 0};
    int n1 = 3;

    // Polynomial B = 3x^2 + 1
    int coeff2[] = {3, 1};
    int exp2[]   = {2, 0};
    int n2 = 2;

    cout << "Polynomial A: ";
    display(coeff1, exp1, n1);

    cout << "Polynomial B: ";
    display(coeff2, exp2, n2);

    int coeff3[20], exp3[20], n3;

    // Addition
    addPoly(coeff1, exp1, n1,
            coeff2, exp2, n2,
            coeff3, exp3, n3);
    cout << "A + B = ";
    display(coeff3, exp3, n3);

    // Multiplication
    multiplyPoly(coeff1, exp1, n1,
                 coeff2, exp2, n2,
                 coeff3, exp3, n3);
    cout << "A * B = ";
    display(coeff3, exp3, n3);

    return 0;
}
