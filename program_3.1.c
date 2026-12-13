/* Lab 3.1: Linear queue using an array - Insert, Delete, Display */
#include <stdio.h>
#include <stdlib.h>
#define MAX 3

int q[MAX], front = 0, rear = -1;

int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    return x;
}

void insert(int x)
{
    if (rear == MAX - 1) {
        printf("Queue Overflow! Cannot insert %d\n", x);
        return;
    }
    q[++rear] = x;
    printf("%d inserted\n", x);
}

void delete(void)
{
    if (front > rear) {
        printf("Queue Empty! Nothing to delete\n");
        return;
    }
    printf("Deleted element: %d\n", q[front++]);
    if (front > rear) {             /* reset once the queue is empty */
        front = 0;
        rear = -1;
    }
}

void display(void)
{
    int i;
    if (front > rear) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front to rear): ");
    for (i = front; i <= rear; i++)
        printf("%d ", q[i]);
    printf("\n");
}

int main(void)
{
    printf("--- LINEAR QUEUE (size %d) ---\n", MAX);
    printf("1.Insert  2.Delete  3.Display  4.Exit\n");
    while (1) {
        printf("Enter choice: ");
        switch (readInt()) {
        case 1: printf("Enter element: "); insert(readInt()); break;
        case 2: delete(); break;
        case 3: display(); break;
        case 4: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
