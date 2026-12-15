#include <stdio.h>
#define MAX 100
int main()
{
    int HT[MAX], n, m, key;
    int i, address, count;
    printf("Enter the size of hash table: ");
    scanf("%d", &m);
    for(i = 0; i < m; i++)
    {
        HT[i] = -1;
    }
    printf("Enter number of employee records: ");
    scanf("%d", &n);
    for(i = 0; i < n; i++)
    {
        printf("Enter 4-digit employee key: ");
        scanf("%d", &key);
        address = key % m;
        count = 0;
        while(HT[address] != -1 && count < m)
        {
            address = (address + 1) % m;
            count++;
        }
        if(count == m)
        {
            printf("Hash table is full. Cannot insert %d\n", key);
        }
        else
        {
            HT[address] = key;
            printf("Key %d inserted at address %d\n",key, address);
        }
    }
    printf("\nHash Table:\n");
    printf("Address\tKey\n");
    for(i = 0; i < m; i++)
    {
        printf("%d\t", i);
        if(HT[i] == -1)
            printf("EMPTY\n");
        else
            printf("%d\n", HT[i]);
    }
    return 0;
}
