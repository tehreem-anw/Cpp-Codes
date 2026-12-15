#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// Generic Stack template so it works for both char (operators) and int (numbers)
template <typename T>
class Stack {
private:
    T* arr;
    int topIdx;
    int capacity;

public:
    Stack(int cap) {
        capacity = cap;
        arr = new T[capacity];
        topIdx = -1;
    }

    ~Stack() {
        delete[] arr;
    }

    bool isEmpty() { return topIdx == -1; }
    bool isFull() { return topIdx == capacity - 1; }

    void push(T val) {
        if (isFull()) return;
        arr[++topIdx] = val;
    }

    T pop() {
        if (isEmpty()) return T();
        return arr[topIdx--];
    }

    T top() {
        if (isEmpty()) return T();
        return arr[topIdx];
    }
};

// 1. Helper: Operator precedence
int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return -1;
}

// 2. Convert Infix expression to Postfix
string infixToPostfix(string infix) {
    Stack<char> st(infix.length());
    string postfix = "";

    for (int i = 0; i < infix.length(); i++) {
        char ch = infix[i];

        if (ch == ' ') continue; // Ignore spaces

        // If operand (letter or digit), add directly to output
        if (isalnum(ch)) {
            postfix += ch;
        }
        // If '(', push to stack
        else if (ch == '(') {
            st.push(ch);
        }
        // If ')', pop until '(' is found
        else if (ch == ')') {
            while (!st.isEmpty() && st.top() != '(') {
                postfix += st.pop();
            }
            if (!st.isEmpty()) st.pop(); // Discard '('
        }
        // If operator (+, -, *, /, ^)
        else {
            while (!st.isEmpty() && precedence(ch) <= precedence(st.top())) {
                // '^' is right-associative, so don't pop another '^' of equal precedence
                if (ch == '^' && st.top() == '^') break;
                postfix += st.pop();
            }
            st.push(ch);
        }
    }

    // Pop all remaining operators
    while (!st.isEmpty()) {
        postfix += st.pop();
    }

    return postfix;
}

// 3. Evaluate a numeric Postfix expression (single-digit operands)
int evaluatePostfix(string postfix) {
    Stack<int> st(postfix.length());

    for (int i = 0; i < postfix.length(); i++) {
        char ch = postfix[i];

        if (ch == ' ') continue;

        // If digit, push its integer value
        if (isdigit(ch)) {
            st.push(ch - '0');
        }
        // If operator, pop two operands and apply
        else {
            int val2 = st.pop(); // Second operand (top of stack)
            int val1 = st.pop(); // First operand

            switch (ch) {
                case '+': st.push(val1 + val2); break;
                case '-': st.push(val1 - val2); break;
                case '*': st.push(val1 * val2); break;
                case '/': st.push(val1 / val2); break;
                case '^': st.push(pow(val1, val2)); break;
            }
        }
    }

    return st.pop();
}

int main() {
    // Part 1: Algebraic Infix -> Postfix
    string expr1 = "a+b*(c^d-e)^(f+g*h)-i";
    cout << "Infix:   " << expr1 << endl;
    cout << "Postfix: " << infixToPostfix(expr1) << endl;
    cout << "-----------------------------" << endl;

    // Part 2: Numeric Infix -> Postfix -> Evaluation
    string expr2 = "(5+3)*2-8/4";
    string post2 = infixToPostfix(expr2);
    cout << "Infix:     " << expr2 << endl;
    cout << "Postfix:   " << post2 << endl;
    cout << "Evaluated: " << evaluatePostfix(post2) << endl;

    return 0;
}
