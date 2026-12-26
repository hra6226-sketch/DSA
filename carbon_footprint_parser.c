#include <stdio.h>
#include <ctype.h>

#define MAX 100

int precedence(char op)
{
    switch (op) {
        case '^': return 3;
        case '*':
        case '/': return 2;
        case '+':
        case '-': return 1;
        default: return 0;
    }
}

int isOperator(char ch)
{
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^';
}

void infixToPostfix(const char infix[], char postfix[])
{
    char stack[MAX];
    int top = -1, j = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isspace((unsigned char)ch))
            continue;

        if (isalnum((unsigned char)ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            stack[++top] = ch;
        } else if (ch == ')') {
            while (top >= 0 && stack[top] != '(')
                postfix[j++] = stack[top--];

            if (top >= 0 && stack[top] == '(')
                top--;
        } else if (isOperator(ch)) {
            while (top >= 0 && isOperator(stack[top]) &&
                   (precedence(stack[top]) > precedence(ch) ||
                   (precedence(stack[top]) == precedence(ch) && ch != '^'))) {
                postfix[j++] = stack[top--];
            }
            stack[++top] = ch;
        }
    }

    while (top >= 0) {
        if (stack[top] != '(')
            postfix[j++] = stack[top];
        top--;
    }

    postfix[j] = '\0';
}

int main(void)
{
    char infix[MAX], postfix[MAX];

    printf("CARBON FOOTPRINT FORMULA PARSER\n");
    printf("Enter infix expression: ");
    if (fgets(infix, sizeof(infix), stdin) == NULL)
        return 1;

    infixToPostfix(infix, postfix);

    printf("Postfix expression: %s\n", postfix);
    printf("Note: This program converts the formula; it does not calculate actual carbon emissions.\n");
    return 0;
}
