/* Lab 2.2 (practice program - the actual question is announced in the lab)
   Evaluate a postfix expression with single-digit operands */
#include <stdio.h>
#include <ctype.h>
#define MAX 100

int main(void)
{
    char exp[MAX];
    int stack[MAX], top = -1, i, a, b;

    printf("Enter postfix expression (single digits): ");
    if (scanf("%99s", exp) != 1) return 0;

    for (i = 0; exp[i] != '\0'; i++) {
        if (isdigit((unsigned char)exp[i])) {
            stack[++top] = exp[i] - '0';
            continue;
        }
        if (top < 1) {
            printf("Invalid expression\n");
            return 1;
        }
        b = stack[top--];
        a = stack[top--];
        switch (exp[i]) {
        case '+': stack[++top] = a + b; break;
        case '-': stack[++top] = a - b; break;
        case '*': stack[++top] = a * b; break;
        case '/':
            if (b == 0) {
                printf("Error: division by zero\n");
                return 1;
            }
            stack[++top] = a / b;
            break;
        default:
            printf("Invalid operator %c\n", exp[i]);
            return 1;
        }
        printf("%d %c %d = %d\n", a, exp[i], b, stack[top]);
    }
    if (top != 0) {
        printf("Invalid expression\n");
        return 1;
    }
    printf("Result = %d\n", stack[top]);
    return 0;
}
