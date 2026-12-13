/* Lab 2.1: Convert a valid parenthesized infix expression to postfix */
#include <stdio.h>
#include <ctype.h>
#define MAX 100

char stack[MAX];
int top = -1;

int precedence(char op)
{
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;                       /* '(' */
}

void infixToPostfix(const char *in, char *out)
{
    int i, j = 0;
    char c;
    for (i = 0; in[i] != '\0'; i++) {
        c = in[i];
        if (isalnum((unsigned char)c)) {
            out[j++] = c;
        } else if (c == '(') {
            stack[++top] = c;
        } else if (c == ')') {
            while (top >= 0 && stack[top] != '(')
                out[j++] = stack[top--];
            top--;                  /* discard '(' */
        } else {
            while (top >= 0 && precedence(stack[top]) >= precedence(c))
                out[j++] = stack[top--];
            stack[++top] = c;
        }
    }
    while (top >= 0)
        out[j++] = stack[top--];
    out[j] = '\0';
}

int main(void)
{
    char infix[MAX], postfix[MAX];
    printf("Enter a valid infix expression: ");
    if (scanf("%99s", infix) != 1) return 0;
    infixToPostfix(infix, postfix);
    printf("Postfix expression: %s\n", postfix);
    return 0;
}
