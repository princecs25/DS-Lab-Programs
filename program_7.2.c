/* Lab 7.2 (practice program - the actual question is announced in the lab)
   Check whether a doubly linked list is a palindrome */
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev, *next;
};

struct node *head = NULL, *tail = NULL;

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
    n->prev = n->next = NULL;
    return n;
}

void insertEnd(int x)
{
    struct node *n = newNode(x);
    if (head == NULL) {
        head = tail = n;
        return;
    }
    n->prev = tail;
    tail->next = n;
    tail = n;
}

void createList(void)
{
    int n, i;
    printf("Enter number of nodes: ");
    n = readInt();
    if (n > 0) printf("Enter %d values: ", n);
    for (i = 0; i < n; i++)
        insertEnd(readInt());
}

void display(void)
{
    struct node *t;
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    printf("List: NULL <- ");
    for (t = head; t != NULL; t = t->next)
        printf("%d%s", t->data, t->next ? " <-> " : " -> NULL\n");
}

int isPalindrome(void)
{
    struct node *l = head, *r = tail;
    while (l != NULL && l != r && r->next != l) {
        if (l->data != r->data) return 0;
        l = l->next;
        r = r->prev;
    }
    return 1;
}

int main(void)
{
    createList();
    display();
    if (isPalindrome())
        printf("The list is a palindrome\n");
    else
        printf("The list is NOT a palindrome\n");
    return 0;
}
