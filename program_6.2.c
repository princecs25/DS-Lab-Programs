/* Lab 6.2: Stack and Queue operations using a singly linked list */
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    return x;
}

struct node *newNode(int x)
{
    struct node *n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    n->data = x;
    n->next = NULL;
    return n;
}

struct node *insertEnd(struct node *head, int x)
{
    struct node *t, *n = newNode(x);
    if (head == NULL) return n;
    for (t = head; t->next != NULL; t = t->next)
        ;
    t->next = n;
    return head;
}

struct node *createList(void)
{
    struct node *head = NULL;
    int n, i;
    printf("Enter number of nodes: ");
    n = readInt();
    if (n > 0) printf("Enter %d values: ", n);
    for (i = 0; i < n; i++)
        head = insertEnd(head, readInt());
    return head;
}

void display(struct node *head)
{
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("List: ");
    for (; head != NULL; head = head->next)
        printf("%d -> ", head->data);
    printf("NULL\n");
}

/* stack: push and pop at the front */
struct node *push(struct node *top, int x)
{
    struct node *n = newNode(x);
    n->next = top;
    return n;
}

/* used for both pop and dequeue: remove the front node */
struct node *removeFront(struct node *head, const char *emptyMsg)
{
    struct node *t = head;
    if (head == NULL) {
        printf("%s\n", emptyMsg);
        return NULL;
    }
    head = head->next;
    printf("Removed %d\n", t->data);
    free(t);
    return head;
}

int main(void)
{
    struct node *stack = NULL, *queue = NULL;
    printf("STACK: 1.Push 2.Pop 3.Display\n");
    printf("QUEUE: 4.Enqueue 5.Dequeue 6.Display   7.Exit\n");
    while (1) {
        printf("Enter choice: ");
        switch (readInt()) {
        case 1: printf("Enter value: "); stack = push(stack, readInt()); break;
        case 2: stack = removeFront(stack, "Stack Underflow"); break;
        case 3: printf("Stack (top first) "); display(stack); break;
        case 4: printf("Enter value: "); queue = insertEnd(queue, readInt()); break;
        case 5: queue = removeFront(queue, "Queue Empty"); break;
        case 6: printf("Queue (front first) "); display(queue); break;
        case 7: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
