/* Lab 3.2: Circular queue using an array - Insert, Delete, Display */
#include <stdio.h>
#include <stdlib.h>
#define MAX 3

int q[MAX], front = -1, rear = -1;

int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    return x;
}

void insert(int x)
{
    if (front == (rear + 1) % MAX) {
        printf("Queue Overflow! Cannot insert %d\n", x);
        return;
    }
    if (front == -1) front = 0;
    rear = (rear + 1) % MAX;
    q[rear] = x;
    printf("%d inserted at index %d\n", x, rear);
}

void delete(void)
{
    if (front == -1) {
        printf("Queue Empty! Nothing to delete\n");
        return;
    }
    printf("Deleted element: %d\n", q[front]);
    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % MAX;
}

void display(void)
{
    int i;
    if (front == -1) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front to rear): ");
    for (i = front; i != rear; i = (i + 1) % MAX)
        printf("%d ", q[i]);
    printf("%d\n", q[rear]);
}

int main(void)
{
    printf("--- CIRCULAR QUEUE (size %d) ---\n", MAX);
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
