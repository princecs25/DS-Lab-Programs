/* Lab 4.2 (practice program - the actual question is announced in the lab)
   Find the middle element, count the nodes and search for a value */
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

int main(void)
{
    struct node *head, *slow, *fast, *t;
    int key, pos = 1, count = 0;

    head = createList();
    display(head);
    if (head == NULL) return 0;

    for (t = head; t != NULL; t = t->next)
        count++;
    printf("Number of nodes: %d\n", count);

    slow = fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    printf("Middle element: %d\n", slow->data);

    printf("Enter value to search: ");
    key = readInt();
    for (t = head; t != NULL && t->data != key; t = t->next)
        pos++;
    if (t != NULL)
        printf("%d found at position %d\n", key, pos);
    else
        printf("%d not found\n", key);
    return 0;
}
