#include <stdio.h>
#include <ctype.h>

char stack[100];
int top = -1;
char output[100];
int j = 0;

// Key Functions
int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}

// Main Conversion Logic
void infixToPostfix(char *exp) {
    for (int i = 0; exp[i] != '\0'; i++) {

        if (isalnum(exp[i])) {
            output[j++] = exp[i];
        }
        else if (exp[i] == '(') {
            push(exp[i]);
        }
        else if (exp[i] == ')') {
            while (stack[top] != '(') {
                output[j++] = pop();
            }
            pop(); // remove '('
        }
        else {
            while (top >= 0 && precedence(stack[top]) >= precedence(exp[i])) {
                output[j++] = pop();
            }
            push(exp[i]);
        }
    }

    while (top >= 0) {
        output[j++] = pop();
    }

    output[j] = '\0';
}

int main() {
    char exp[100];

    printf("Enter infix expression: ");
    scanf("%s", exp);

    infixToPostfix(exp);

    printf("Postfix expression: %s\n", output);

    return 0;
}