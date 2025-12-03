#include <iostream>
#include <stack>
#include <tuple>
using namespace std;

long long factorial_recursive(int n) {
    if (n == 0 || n == 1)
        return 1;
    return n * factorial_recursive(n - 1);
}

long long factorial_stack(int n) {
    stack<int> s;
    long long result = 1;
    while (n > 1) {
        s.push(n);
        n--;
    }
    while (!s.empty()) {
        result *= s.top();
        s.pop();
    }
    return result;
}

void hanoi_recursive(int n, char src, char aux, char dest) {
    if (n == 1) {
        cout << "Move disk 1 from " << src << " → " << dest << endl;
        return;
    }
    hanoi_recursive(n - 1, src, dest, aux);
    cout << "Move disk " << n << " from " << src << " → " << dest << endl;
    hanoi_recursive(n - 1, aux, src, dest);
}

void hanoi_stack(int n, char src, char aux, char dest) {
    stack<tuple<int, char, char, char, bool>> s;
    s.push({n, src, aux, dest, false});

    while (!s.empty()) {
        auto [n, src, aux, dest, done] = s.top();
        s.pop();

        if (n == 1) {
            cout << "Move disk 1 from " << src << " → " << dest << endl;
        } else if (!done) {
            s.push({n - 1, aux, src, dest, false});
            s.push({n, src, aux, dest, true});
            s.push({n - 1, src, dest, aux, false});
        } else {
            cout << "Move disk " << n << " from " << src << " → " << dest << endl;
        }
    }
}

int main() {
    int n = 5;
    cout << "Recursive Factorial(" << n << ") = " << factorial_recursive(n) << endl;
    cout << "Stack Simulated Factorial(" << n << ") = " << factorial_stack(n) << endl;

    int disks = 3;
    cout << "\nRecursive Tower of Hanoi:\n";
    hanoi_recursive(disks, 'A', 'B', 'C');

    cout << "\nStack Simulated Tower of Hanoi:\n";
    hanoi_stack(disks, 'A', 'B', 'C');

    return 0;
}


