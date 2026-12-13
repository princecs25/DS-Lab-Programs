/* Lab 1: Stack using an array - Push, Pop, Display */
#include <stdio.h>
#include <stdlib.h>
#define MAX 3

int stack[MAX], top = -1;

int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    return x;
}

void push(int x)
{
    if (top == MAX - 1) {
        printf("Stack Overflow! Cannot push %d\n", x);
        return;
    }
    stack[++top] = x;
    printf("%d pushed to stack\n", x);
}

void pop(void)
{
    if (top == -1) {
        printf("Stack Underflow! Stack is empty\n");
        return;
    }
    printf("Popped element: %d\n", stack[top--]);
}

void display(void)
{
    int i;
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom): ");
    for (i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\n");
}

int main(void)
{
    printf("--- STACK (size %d) ---\n", MAX);
    printf("1.Push  2.Pop  3.Display  4.Exit\n");
    while (1) {
        printf("Enter choice: ");
        switch (readInt()) {
        case 1: printf("Enter element: "); push(readInt()); break;
        case 2: pop(); break;
        case 3: display(); break;
        case 4: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
