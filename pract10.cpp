#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cmath>
#include <algorithm> // ✅ for reverse()
#include <vector>
using namespace std;

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

string infixToPostfix(const string &infix) {
    stack<char> st;
    string output;
    string token;
    istringstream iss(infix);

    while (iss >> token) {
        if (isdigit(token[0])) {
            output += token + " ";
        } else if (token[0] == '(') {
            st.push('(');
        } else if (token[0] == ')') {
            while (!st.empty() && st.top() != '(') {
                output += st.top();
                output += " ";
                st.pop();
            }
            if (st.empty()) throw runtime_error("Error: Mismatched parentheses");
            st.pop();
        } else if (isOperator(token[0])) {
            while (!st.empty() && precedence(st.top()) >= precedence(token[0])) {
                output += st.top();
                output += " ";
                st.pop();
            }
            st.push(token[0]);
        } else {
            throw runtime_error("Error: Invalid token " + token);
        }
    }

    while (!st.empty()) {
        if (st.top() == '(') throw runtime_error("Error: Mismatched parentheses");
        output += st.top();
        output += " ";
        st.pop();
    }

    return output;
}

string infixToPrefix(string infix) {
    vector<string> tokens;
    string token;
    istringstream iss(infix);
    while (iss >> token) tokens.push_back(token);

    reverse(tokens.begin(), tokens.end());
    for (string &t : tokens) {
        if (t == "(") t = ")";
        else if (t == ")") t = "(";
    }

    string reversedInfix;
    for (auto &t : tokens) reversedInfix += t + " ";

    string postfix = infixToPostfix(reversedInfix);
    stringstream ss(postfix);
    vector<string> postTokens;
    while (ss >> token) postTokens.push_back(token);
    reverse(postTokens.begin(), postTokens.end());

    string result;
    for (auto &t : postTokens) result += t + " ";
    return result;
}

double evaluatePostfix(const string &postfix) {
    stack<double> st;
    string token;
    istringstream iss(postfix);

    while (iss >> token) {
        if (isdigit(token[0])) {
            st.push(stod(token));
        } else if (isOperator(token[0])) {
            if (st.size() < 2) throw runtime_error("Error: Insufficient operands");
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();

            switch (token[0]) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/': if (b == 0) throw runtime_error("Error: Division by zero"); st.push(a / b); break;
                case '^': st.push(pow(a, b)); break;
            }
        } else {
            throw runtime_error("Error: Invalid token " + token);
        }
    }

    if (st.size() != 1) throw runtime_error("Error: Invalid postfix expression");
    return st.top();
}

int main() {
    string infix;
    cout << "Enter infix expression (space separated): ";
    getline(cin, infix);

    try {
        string postfix = infixToPostfix(infix);
        string prefix = infixToPrefix(infix);
        cout << "\nPostfix: " << postfix;
        cout << "\nPrefix : " << prefix;
        cout << "\nResult : " << evaluatePostfix(postfix) << endl;
    } catch (const exception &e) {
        cerr << e.what() << endl;
    }
}
