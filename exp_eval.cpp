#include<iostream>
#include<vector>
using namespace std;

int precedence(char op) {
    if (op == '+' || op == '-') return 1; // Lowest precedence
    if (op == '*' || op == '/') return 2; // Higher precedence
    if (op == '^') return 3; // Highest precedence
    return 0; // Default case
}

bool isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}
bool isOperand(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); // Check if character is an operand
}
bool isLeftPar(char c) {
    return (c == '('); // Check if character is a parenthesis
}
bool isRightPar(char c) {
    return (c == ')'); // Check if character is a parenthesis
}

class infixexp{
    vector<char> infix;
    vector<char> operands;
    vector<char> operators;
public:
    infixexp(string s) {
        for (char c : s) {
            infix.push_back(c); // Store each character in the infix vector
        }
    }
    void displayInfix() {
        cout << "Infix Expression: ";
        for (char c : infix) {
            cout << c; // Display the infix expression
        }
        cout << endl;
    }
    void convertToPostfix() {
    operands.clear();
    operators.clear();

    for (char c : infix) {
        if (isOperand(c)) {
            operands.push_back(c);
        }
        else if (isLeftPar(c)) {
            operators.push_back(c);
        }
        else if (isRightPar(c)) {
            while (!operators.empty() && !isLeftPar(operators.back())) {
                operands.push_back(operators.back());
                operators.pop_back();
            }
            if (!operators.empty()) operators.pop_back(); // pop '('
        }
        else if (isOperator(c)) {
            while (!operators.empty() &&
                   ((precedence(operators.back()) > precedence(c)) ||
                    (precedence(operators.back()) == precedence(c) && c != '^'))) {
                operands.push_back(operators.back());
                operators.pop_back();
            }
            operators.push_back(c);
        }
    }
    while (!operators.empty()) {
        operands.push_back(operators.back());
        operators.pop_back();
    }
}

    void displayPostfix() {
        cout << "Postfix Expression: ";
        for (char c : operands) {
            cout << c; // Display the postfix expression
        }
       }
    }; 
int main(){
    string e = "a+b*((c-d)/e*f)+g";
    infixexp exp(e);
    exp.displayInfix(); // Display the infix expression
    exp.convertToPostfix(); // Convert infix to postfix
    exp.displayPostfix(); // Display the postfix expression
    cout << endl;
    return 0;

}
