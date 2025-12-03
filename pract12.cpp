#include <iostream>
#include <queue>
#include <list>
#include <vector>
#include <algorithm>
using namespace std;

class LinearQueue {
    int front, rear, size;
    vector<int> arr;
public:
    LinearQueue(int n) : size(n), front(-1), rear(-1), arr(n) {}
    bool isFull() { return rear == size - 1; }
    bool isEmpty() { return front == -1 || front > rear; }
    void enqueue(int val) {
        if (isFull()) cout << "Queue Overflow!\n";
        else {
            if (front == -1) front = 0;
            arr[++rear] = val;
            cout << "Inserted " << val << endl;
        }
    }
    void dequeue() {
        if (isEmpty()) cout << "Queue Underflow!\n";
        else cout << "Deleted " << arr[front++] << endl;
    }
    void display() {
        if (isEmpty()) cout << "Queue is Empty\n";
        else {
            cout << "Queue: ";
            for (int i = front; i <= rear; i++) cout << arr[i] << " ";
            cout << endl;
        }
    }
};

class CircularQueue {
    int front, rear, size, count;
    vector<int> arr;
public:
    CircularQueue(int n) : size(n), front(0), rear(-1), count(0), arr(n) {}
    bool isFull() { return count == size; }
    bool isEmpty() { return count == 0; }
    void enqueue(int val) {
        if (isFull()) cout << "Queue Overflow!\n";
        else {
            rear = (rear + 1) % size;
            arr[rear] = val;
            count++;
            cout << "Inserted " << val << endl;
        }
    }
    void dequeue() {
        if (isEmpty()) cout << "Queue Underflow!\n";
        else {
            cout << "Deleted " << arr[front] << endl;
            front = (front + 1) % size;
            count--;
        }
    }
    void display() {
        if (isEmpty()) cout << "Queue is Empty\n";
        else {
            cout << "Queue: ";
            for (int i = 0; i < count; i++)
                cout << arr[(front + i) % size] << " ";
            cout << endl;
        }
    }
};

class Deque {
    list<int> dq;
public:
    void insertFront(int val) { dq.push_front(val); }
    void insertRear(int val) { dq.push_back(val); }
    void deleteFront() {
        if (dq.empty()) cout << "Underflow!\n";
        else { cout << "Deleted " << dq.front() << endl; dq.pop_front(); }
    }
    void deleteRear() {
        if (dq.empty()) cout << "Underflow!\n";
        else { cout << "Deleted " << dq.back() << endl; dq.pop_back(); }
    }
    void display() {
        if (dq.empty()) cout << "Deque is Empty\n";
        else {
            cout << "Deque: ";
            for (int x : dq) cout << x << " ";
            cout << endl;
        }
    }
};

class PriorityQueue {
    vector<int> pq;
    bool ascending;
public:
    PriorityQueue(bool asc = true) : ascending(asc) {}
    void enqueue(int val) {
        pq.push_back(val);
        if (ascending) sort(pq.begin(), pq.end());
        else sort(pq.begin(), pq.end(), greater<int>());
        cout << "Inserted " << val << endl;
    }
    void dequeue() {
        if (pq.empty()) cout << "Underflow!\n";
        else {
            cout << "Deleted " << pq.front() << endl;
            pq.erase(pq.begin());
        }
    }
    void display() {
        if (pq.empty()) cout << "Priority Queue is Empty\n";
        else {
            cout << "Priority Queue: ";
            for (int x : pq) cout << x << " ";
            cout << endl;
        }
    }
};

struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};
class LinkedQueue {
    Node* front;
    Node* rear;
public:
    LinkedQueue() : front(nullptr), rear(nullptr) {}
    void enqueue(int val) {
        Node* temp = new Node(val);
        if (!rear) front = rear = temp;
        else { rear->next = temp; rear = temp; }
        cout << "Inserted " << val << endl;
    }
    void dequeue() {
        if (!front) cout << "Underflow!\n";
        else {
            cout << "Deleted " << front->data << endl;
            Node* temp = front;
            front = front->next;
            if (!front) rear = nullptr;
            delete temp;
        }
    }
    void display() {
        if (!front) cout << "Queue is Empty\n";
        else {
            Node* temp = front;
            cout << "Queue: ";
            while (temp) {
                cout << temp->data << " ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
};

int main() {
    int choice;
    while (true) {
        cout << "\n========= QUEUE IMPLEMENTATION MENU =========\n";
        cout << "1. Linear Queue\n2. Circular Queue\n3. Input Restricted Deque\n";
        cout << "4. Output Restricted Deque\n5. Priority Queue (Ascending)\n";
        cout << "6. Priority Queue (Descending)\n7. Linked Queue\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 0) break;
        int n, val, ch;
        switch (choice) {
            case 1: {
                cout << "Enter size: "; cin >> n;
                LinearQueue q(n);
                do {
                    cout << "\n1.Enqueue 2.Dequeue 3.Display 0.Back: ";
                    cin >> ch;
                    if (ch == 1) { cout << "Enter value: "; cin >> val; q.enqueue(val); }
                    else if (ch == 2) q.dequeue();
                    else if (ch == 3) q.display();
                } while (ch != 0);
                break;
            }
            case 2: {
                cout << "Enter size: "; cin >> n;
                CircularQueue q(n);
                do {
                    cout << "\n1.Enqueue 2.Dequeue 3.Display 0.Back: ";
                    cin >> ch;
                    if (ch == 1) { cout << "Enter value: "; cin >> val; q.enqueue(val); }
                    else if (ch == 2) q.dequeue();
                    else if (ch == 3) q.display();
                } while (ch != 0);
                break;
            }
            case 3: {
                Deque dq;
                do {
                    cout << "\nInput Restricted Deque\n1.Insert Rear 2.Delete Front 3.Delete Rear 4.Display 0.Back: ";
                    cin >> ch;
                    if (ch == 1) { cout << "Enter value: "; cin >> val; dq.insertRear(val); }
                    else if (ch == 2) dq.deleteFront();
                    else if (ch == 3) dq.deleteRear();
                    else if (ch == 4) dq.display();
                } while (ch != 0);
                break;
            }
            case 4: {
                Deque dq;
                do {
                    cout << "\nOutput Restricted Deque\n1.Insert Front 2.Insert Rear 3.Delete Front 4.Display 0.Back: ";
                    cin >> ch;
                    if (ch == 1) { cout << "Enter value: "; cin >> val; dq.insertFront(val); }
                    else if (ch == 2) { cout << "Enter value: "; cin >> val; dq.insertRear(val); }
                    else if (ch == 3) dq.deleteFront();
                    else if (ch == 4) dq.display();
                } while (ch != 0);
                break;
            }
            case 5: {
                PriorityQueue pq(true);
                do {
                    cout << "\nPriority Queue (Ascending)\n1.Enqueue 2.Dequeue 3.Display 0.Back: ";
                    cin >> ch;
                    if (ch == 1) { cout << "Enter value: "; cin >> val; pq.enqueue(val); }
                    else if (ch == 2) pq.dequeue();
                    else if (ch == 3) pq.display();
                } while (ch != 0);
                break;
            }
            case 6: {
                PriorityQueue pq(false);
                do {
                    cout << "\nPriority Queue (Descending)\n1.Enqueue 2.Dequeue 3.Display 0.Back: ";
                    cin >> ch;
                    if (ch == 1) { cout << "Enter value: "; cin >> val; pq.enqueue(val); }
                    else if (ch == 2) pq.dequeue();
                    else if (ch == 3) pq.display();
                } while (ch != 0);
                break;
            }
            case 7: {
                LinkedQueue lq;
                do {
                    cout << "\nLinked Queue\n1.Enqueue 2.Dequeue 3.Display 0.Back: ";
                    cin >> ch;
                    if (ch == 1) { cout << "Enter value: "; cin >> val; lq.enqueue(val); }
                    else if (ch == 2) lq.dequeue();
                    else if (ch == 3) lq.display();
                } while (ch != 0);
                break;
            }
            default: cout << "Invalid Choice!\n";
        }
    }
    cout << "Exiting Program...\n";
    return 0;
}

