/* Lab 4.1: Singly linked list - create, insert (first / any position / end), display */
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

struct node *insertFirst(struct node *head, int x)
{
    struct node *n = newNode(x);
    n->next = head;
    return n;
}

struct node *insertAt(struct node *head, int x, int pos)
{
    struct node *t = head, *n;
    int i;
    if (pos == 1) return insertFirst(head, x);
    for (i = 1; t != NULL && i < pos - 1; i++)
        t = t->next;
    if (pos < 1 || t == NULL) {
        printf("Invalid position\n");
        return head;
    }
    n = newNode(x);
    n->next = t->next;
    t->next = n;
    return head;
}

int main(void)
{
    struct node *head = NULL;
    int x;
    printf("1.Create 2.InsertFirst 3.InsertAtPos 4.InsertEnd 5.Display 6.Exit\n");
    while (1) {
        printf("Enter choice: ");
        switch (readInt()) {
        case 1: head = createList(); break;
        case 2: printf("Enter value: "); head = insertFirst(head, readInt()); break;
        case 3: printf("Enter value and position: ");
                x = readInt();
                head = insertAt(head, x, readInt());
                break;
        case 4: printf("Enter value: "); head = insertEnd(head, readInt()); break;
        case 5: display(head); break;
        case 6: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
