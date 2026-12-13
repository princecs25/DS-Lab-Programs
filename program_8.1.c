/* Lab 8.1: Binary Search Tree - construct, traverse (in, pre, post), display */
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    return x;
}

struct node *insert(struct node *root, int x)
{
    if (root == NULL) {
        root = (struct node *)malloc(sizeof(struct node));
        if (root == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        root->data = x;
        root->left = root->right = NULL;
    } else if (x < root->data) {
        root->left = insert(root->left, x);
    } else if (x > root->data) {
        root->right = insert(root->right, x);
    } else {
        printf("Duplicate %d ignored\n", x);
    }
    return root;
}

/* prints the tree sideways: root at the left, right subtree on top */
void show(struct node *root, int level)
{
    int i;
    if (root == NULL) return;
    show(root->right, level + 1);
    for (i = 0; i < level; i++)
        printf("      ");
    printf("%d\n", root->data);
    show(root->left, level + 1);
}

void inorder(struct node *r)
{
    if (r == NULL) return;
    inorder(r->left);
    printf("%d ", r->data);
    inorder(r->right);
}

void preorder(struct node *r)
{
    if (r == NULL) return;
    printf("%d ", r->data);
    preorder(r->left);
    preorder(r->right);
}

void postorder(struct node *r)
{
    if (r == NULL) return;
    postorder(r->left);
    postorder(r->right);
    printf("%d ", r->data);
}

int main(void)
{
    struct node *root = NULL;
    int n, i;
    printf("Enter number of nodes: ");
    n = readInt();
    if (n <= 0) {
        printf("Tree is empty\n");
        return 0;
    }
    printf("Enter %d values: ", n);
    for (i = 0; i < n; i++)
        root = insert(root, readInt());

    printf("\nIn-order   : "); inorder(root);
    printf("\nPre-order  : "); preorder(root);
    printf("\nPost-order : "); postorder(root);
    printf("\n\nTree (rotated 90 degrees):\n");
    show(root, 0);
    return 0;
}
