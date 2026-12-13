/* Lab 5.2 (practice program - the actual question is announced in the lab)
   Remove duplicate values from a linked list */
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

void removeDuplicates(struct node *head)
{
    struct node *p, *q, *t;
    for (p = head; p != NULL; p = p->next) {
        q = p;
        while (q->next != NULL) {
            if (q->next->data == p->data) {
                t = q->next;
                q->next = t->next;
                free(t);
            } else {
                q = q->next;
            }
        }
    }
}

int main(void)
{
    struct node *head = createList();
    printf("Before:\n");
    display(head);
    removeDuplicates(head);
    printf("After removing duplicates:\n");
    display(head);
    return 0;
}
