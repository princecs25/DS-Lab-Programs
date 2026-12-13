/* Lab 5.1: Singly linked list - create, delete (first / specified / last), display */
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

struct node *deleteFirst(struct node *head)
{
    struct node *t = head;
    if (head == NULL) {
        printf("List is empty\n");
        return NULL;
    }
    head = head->next;
    printf("Deleted %d\n", t->data);
    free(t);
    return head;
}

struct node *deleteValue(struct node *head, int x)
{
    struct node *t = head, *prev = NULL;
    while (t != NULL && t->data != x) {
        prev = t;
        t = t->next;
    }
    if (t == NULL) {
        printf("%d not found\n", x);
        return head;
    }
    if (prev == NULL)
        head = t->next;
    else
        prev->next = t->next;
    printf("Deleted %d\n", t->data);
    free(t);
    return head;
}

struct node *deleteLast(struct node *head)
{
    struct node *t = head, *prev = NULL;
    if (head == NULL) {
        printf("List is empty\n");
        return NULL;
    }
    while (t->next != NULL) {
        prev = t;
        t = t->next;
    }
    if (prev == NULL)
        head = NULL;
    else
        prev->next = NULL;
    printf("Deleted %d\n", t->data);
    free(t);
    return head;
}

int main(void)
{
    struct node *head = NULL;
    printf("1.Create 2.DelFirst 3.DelValue 4.DelLast 5.Display 6.Exit\n");
    while (1) {
        printf("Enter choice: ");
        switch (readInt()) {
        case 1: head = createList(); break;
        case 2: head = deleteFirst(head); break;
        case 3: printf("Enter value to delete: "); head = deleteValue(head, readInt()); break;
        case 4: head = deleteLast(head); break;
        case 5: display(head); break;
        case 6: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
