
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char ch) {
    if (top < MAX - 1) {
        stack[++top] = ch;
    }
}

char pop(void) {
    if (top >= 0) {
        return stack[top--];
    }
    return '\0';
}

char peek(void) {
    if (top >= 0) {
        return stack[top];
    }
    return '\0';
}

int is_empty(void) {
    return top == -1;
}

int precedence(char op) {
    switch (op) {
        case '^':
            return 3;
        case '*':
        case '/':
        case '%':
            return 2;
        case '+':
        case '-':
            return 1;
        default:
            return 0;
    }
}

int is_right_associative(char op) {
    return op == '^';
}

int infix_to_postfix(const char *infix, char *postfix) {
    int i = 0, k = 0;
    char ch;

    top = -1;

    while ((ch = infix[i++]) != '\0') {
        if (isspace((unsigned char)ch)) {
            continue;
        }

        if (isalnum((unsigned char)ch)) {
            postfix[k++] = ch;
            postfix[k++] = ' ';
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while (!is_empty() && peek() != '(') {
                postfix[k++] = pop();
                postfix[k++] = ' ';
            }
            if (is_empty()) {
                return 0; /* Mismatched closing parenthesis */
            }
            pop(); /* Discard '(' */
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '^') {
            while (!is_empty() && peek() != '(') {
                char top_op = peek();
                int p_top = precedence(top_op);
                int p_curr = precedence(ch);

                if (p_top > p_curr || (p_top == p_curr && !is_right_associative(ch))) {
                    postfix[k++] = pop();
                    postfix[k++] = ' ';
                } else {
                    break;
                }
            }
            push(ch);
        } else {
            return 0; /* Invalid character */
        }
    }

    while (!is_empty()) {
        if (peek() == '(') {
            return 0; /* Unclosed opening parenthesis */
        }
        postfix[k++] = pop();
        postfix[k++] = ' ';
    }

    if (k > 0 && postfix[k - 1] == ' ') {
        k--;
    }
    postfix[k] = '\0';
    return 1;
}

int main(void) {
    char infix[MAX], postfix[MAX * 2];

    printf("Enter an infix expression: ");
    if (!fgets(infix, sizeof(infix), stdin)) {
        printf("Input error.\n");
        return 1;
    }

    infix[strcspn(infix, "\n")] = '\0';

    if (!infix_to_postfix(infix, postfix)) {
        printf("Invalid expression or mismatched parentheses.\n");
        return 1;
    }

    printf("Postfix expression: %s\n", postfix);
    return 0;
}
