#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int key;
    char name[50];
    int used;
} Record;

int m;
Record ht[MAX];

int hash(int key) {
    return key % m;
}

int insert(int key, const char *name) {
    int addr = hash(key);
    int start = addr;

    do {
        if (!ht[addr].used) {
            ht[addr].key = key;
            snprintf(ht[addr].name, sizeof(ht[addr].name), "%s", name);
            ht[addr].used = 1;
            return addr;
        }
        if (ht[addr].key == key)
            return -2;
        addr = (addr + 1) % m;
    } while (addr != start);

    return -1;
}

int search(int key) {
    int addr = hash(key);
    int start = addr;

    do {
        if (!ht[addr].used) return -1;
        if (ht[addr].key == key) return addr;
        addr = (addr + 1) % m;
    } while (addr != start);

    return -1;
}

void display(void) {
    printf("\nHash Table:\n");
    printf("Address\tKey\tName\n");
    for (int i = 0; i < m; i++) {
        if (ht[i].used)
            printf("%02d\t%04d\t%s\n", i, ht[i].key, ht[i].name);
        else
            printf("%02d\t----\t-\n", i);
    }
}

int main(void) {
    int n, key, choice, r;
    char name[50];

    printf("Enter size of hash table m (max %d): ", MAX);
    scanf("%d", &m);
    if (m <= 0 || m > MAX) {
        printf("Invalid table size\n");
        return 1;
    }

    for (int i = 0; i < m; i++) ht[i].used = 0;

    printf("Enter number of employee records N (<= %d): ", m);
    scanf("%d", &n);
    if (n > m) {
        printf("N cannot exceed table size\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter 4-digit key and employee name: ");
        scanf("%d %49s", &key, name);
        if (key < 1000 || key > 9999) {
            printf("Key must be 4-digit. Skipped.\n");
            i--;
            continue;
        }
        r = insert(key, name);
        if (r == -2) {
            printf("Duplicate key %d. Skipped.\n", key);
            i--;
        } else if (r == -1) {
            printf("Table full.\n");
            break;
        } else {
            printf("Key %04d -> H(K) = %02d, stored at address %02d%s\n",
                   key, hash(key), r, (r != hash(key)) ? " (collision resolved)" : "");
        }
    }

    display();

    do {
        printf("\n1. Search  2. Display  3. Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter key to search: ");
            scanf("%d", &key);
            r = search(key);
            if (r >= 0)
                printf("Found at address %02d: %04d %s\n", r, ht[r].key, ht[r].name);
            else
                printf("Key %d not found\n", key);
        } else if (choice == 2) {
            display();
        }
    } while (choice != 3);

    return 0;
}
