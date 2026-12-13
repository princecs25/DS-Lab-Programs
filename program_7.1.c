/* Lab 7.1: Doubly linked list - create, insert left of a node, delete by value, display */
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

struct node *find(int x)
{
    struct node *t = head;
    while (t != NULL && t->data != x)
        t = t->next;
    return t;
}

void insertLeft(int key, int x)
{
    struct node *t = find(key), *n;
    if (t == NULL) {
        printf("%d not found\n", key);
        return;
    }
    n = newNode(x);
    n->next = t;
    n->prev = t->prev;
    if (t->prev != NULL)
        t->prev->next = n;
    else
        head = n;
    t->prev = n;
    printf("%d inserted to the left of %d\n", x, key);
}

void deleteValue(int x)
{
    struct node *t = find(x);
    if (t == NULL) {
        printf("%d not found\n", x);
        return;
    }
    if (t->prev != NULL) t->prev->next = t->next;
    else head = t->next;
    if (t->next != NULL) t->next->prev = t->prev;
    else tail = t->prev;
    free(t);
    printf("%d deleted\n", x);
}

int main(void)
{
    int key;
    printf("1.Create 2.InsertLeft 3.Delete 4.Display 5.Exit\n");
    while (1) {
        printf("Enter choice: ");
        switch (readInt()) {
        case 1: createList(); break;
        case 2: printf("Enter target node value and new value: ");
                key = readInt();
                insertLeft(key, readInt());
                break;
        case 3: printf("Enter value to delete: "); deleteValue(readInt()); break;
        case 4: display(); break;
        case 5: return 0;
        default: printf("Invalid choice\n");
        }
    }
}
