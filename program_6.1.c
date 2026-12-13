/* Lab 6.1: Singly linked list - sort, reverse, concatenate */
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

void sortList(struct node *head)
{
    struct node *i, *j;
    int t;
    for (i = head; i != NULL; i = i->next)
        for (j = i->next; j != NULL; j = j->next)
            if (i->data > j->data) {
                t = i->data;
                i->data = j->data;
                j->data = t;
            }
}

struct node *reverseList(struct node *head)
{
    struct node *prev = NULL, *next;
    while (head != NULL) {
        next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

struct node *concatenate(struct node *a, struct node *b)
{
    struct node *t;
    if (a == NULL) return b;
    for (t = a; t->next != NULL; t = t->next)
        ;
    t->next = b;
    return a;
}

int main(void)
{
    struct node *a, *b;
    printf("List 1\n");
    a = createList();
    printf("List 2\n");
    b = createList();

    sortList(a);
    printf("List 1 sorted:\n");
    display(a);

    a = reverseList(a);
    printf("List 1 reversed:\n");
    display(a);

    a = concatenate(a, b);
    printf("After concatenating List 2:\n");
    display(a);
    return 0;
}
