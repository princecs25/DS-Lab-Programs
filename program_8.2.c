/* Lab 8.2 (practice program - the actual question is announced in the lab)
   Height, total nodes and leaf nodes of a Binary Search Tree */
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

int height(struct node *r)
{
    int l, h;
    if (r == NULL) return 0;
    l = height(r->left);
    h = height(r->right);
    return 1 + (l > h ? l : h);
}

int countNodes(struct node *r)
{
    if (r == NULL) return 0;
    return 1 + countNodes(r->left) + countNodes(r->right);
}

int countLeaves(struct node *r)
{
    if (r == NULL) return 0;
    if (r->left == NULL && r->right == NULL) return 1;
    return countLeaves(r->left) + countLeaves(r->right);
}

int main(void)
{
    struct node *root = NULL;
    int n, i;
    printf("Enter number of nodes: ");
    n = readInt();
    if (n > 0) printf("Enter %d values: ", n);
    for (i = 0; i < n; i++)
        root = insert(root, readInt());

    printf("\nTree (rotated 90 degrees):\n");
    show(root, 0);
    printf("Height (levels) : %d\n", height(root));
    printf("Total nodes     : %d\n", countNodes(root));
    printf("Leaf nodes      : %d\n", countLeaves(root));
    return 0;
}
