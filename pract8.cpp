#include <iostream>
using namespace std;
struct Node{
    int coeff;
    int pow;
    Node* next;
};

Node* createNode(int c, int p) {
    Node* newNode = new Node();
    newNode->coeff = c;
    newNode->pow = p;
    newNode->next = nullptr;
    return newNode;
}

void append(Node*& head, int c, int p) {
    Node* newNode = createNode(c, p);
    if (!head) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next)
        temp = temp->next;
    temp->next = newNode;
}

Node* addPolynomials(Node* poly1, Node* poly2) {
    Node *result = nullptr, *temp = nullptr;

    while (poly1 && poly2) {
        if (poly1->pow == poly2->pow) {
            append(result, poly1->coeff + poly2->coeff, poly1->pow);
            poly1 = poly1->next;
            poly2 = poly2->next;
        } else if (poly1->pow > poly2->pow) {
            append(result, poly1->coeff, poly1->pow);
            poly1 = poly1->next;
        } else {
            append(result, poly2->coeff, poly2->pow);
            poly2 = poly2->next;
        }
    }

    while (poly1) {
        append(result, poly1->coeff, poly1->pow);
        poly1 = poly1->next;
    }

    while (poly2) {
        append(result, poly2->coeff, poly2->pow);
        poly2 = poly2->next;
    }

    return result;
}

void display(Node* poly) {
    while (poly) {
        cout << poly->coeff << "x^" << poly->pow;
        if (poly->next) cout << " + ";
        poly = poly->next;
    }
    cout << endl;
}

int main() {
    Node* poly1 = nullptr;
    Node* poly2 = nullptr;

    append(poly1, 5, 3);
    append(poly1, 2, 2);
    append(poly1, 3, 0);

    append(poly2, 3, 3);
    append(poly2, -2, 1);
    append(poly2, 4, 0);

    cout << "Polynomial 1: "; display(poly1);
    cout << "Polynomial 2: "; display(poly2);

    Node* result = addPolynomials(poly1, poly2);
    cout << "Sum: "; display(result);

    return 0;
}


