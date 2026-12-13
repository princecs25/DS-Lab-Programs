/* Lab 10: Hashing employee records with H(K) = K mod m and linear probing */
#include <stdio.h>
#include <stdlib.h>
#define MAX 100                      /* addresses are 2-digit: 00 to 99 */

struct employee {
    int key;                         /* 4-digit key, 0 means slot is empty */
    char name[30];
};

int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) exit(0);
    return x;
}

int main(void)
{
    struct employee ht[MAX] = {{0, ""}}, e;
    int m, n, i, j, home, addr;

    printf("Enter size of hash table m (max %d): ", MAX);
    m = readInt();
    if (m < 1 || m > MAX) {
        printf("Invalid table size\n");
        return 1;
    }
    printf("Enter number of employee records N: ");
    n = readInt();

    for (i = 0; i < n; i++) {
        printf("Enter 4-digit key and name: ");
        e.key = readInt();
        if (scanf("%29s", e.name) != 1) exit(0);
        if (e.key < 1000 || e.key > 9999) {
            printf("Key must be 4 digits, try again\n");
            i--;
            continue;
        }
        home = e.key % m;
        for (j = 0; j < m; j++) {
            addr = (home + j) % m;
            if (ht[addr].key == 0 || ht[addr].key == e.key)
                break;
        }
        if (j == m) {
            printf("Hash table is full, cannot insert %d\n", e.key);
            continue;
        }
        if (ht[addr].key == e.key) {
            printf("Duplicate key %d, record not inserted\n", e.key);
            continue;
        }
        ht[addr] = e;
        if (addr != home)
            printf("  Collision at %02d, placed at %02d\n", home, addr);
        else
            printf("  Placed at %02d\n", addr);
    }

    printf("\nHash Table\nAddress  Key   Name\n");
    for (i = 0; i < m; i++) {
        if (ht[i].key != 0)
            printf("%02d       %d  %s\n", i, ht[i].key, ht[i].name);
        else
            printf("%02d       ----  ----\n", i);
    }
    return 0;
}
