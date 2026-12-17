#include <stdio.h>
#include <stdlib.h>

void read(int *p, int n)
{
    int i;

    printf("Enter elements in ascending order:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &p[i]);
    }
}

void display(int *p, int n)
{
    int i;

    printf("Array elements: ");
    for(i = 0; i < n; i++)
    {
        printf("%d ", p[i]);
    }
    printf("\n");
}

void insert(int **p, int *n)
{
    int i, j, key;

    printf("Enter element to insert: ");
    scanf("%d", &key);

    *p = (int *)realloc(*p, (*n + 1) * sizeof(int));

    if(*p == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    i = 0;
    while(i < *n && (*p)[i] < key)
    {
        i++;
    }

    for(j = *n; j > i; j--)
    {
        (*p)[j] = (*p)[j - 1];
    }

    (*p)[i] = key;
    (*n)++;

    printf("Element inserted\n");
}

void del(int *p, int *n)
{
    int i, j, pos;

    printf("Enter position to delete: ");
    scanf("%d", &pos);

    if(pos < 1 || pos > *n)
    {
        printf("Invalid position\n");
        return;
    }

    for(j = pos - 1; j < *n - 1; j++)
    {
        p[j] = p[j + 1];
    }

    (*n)--;

    printf("Element deleted\n");
}

void search(int *p, int n)
{
    int i, key, found = 0;

    printf("Enter key to search: ");
    scanf("%d", &key);

    for(i = 0; i < n; i++)
    {
        if(p[i] == key)
        {
            printf("Element found at position %d\n", i + 1);
            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("Element not found\n");
    }
}

void reverse(int *p, int n)
{
    int i, j, temp;

    for(i = 0, j = n - 1; i < j; i++, j--)
    {
        temp = p[i];
        p[i] = p[j];
        p[j] = temp;
    }

    printf("Array reversed\n");
}

int main()
{
    int *p, n, choice;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    p = (int *)malloc(n * sizeof(int));

    if(p == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    read(p, n);

    do
    {
        printf("\n1. Insert in order");
        printf("\n2. Delete by position");
        printf("\n3. Search by key");
        printf("\n4. Reverse");
        printf("\n5. Display");
        printf("\n6. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                insert(&p, &n);
                display(p, n);
                break;

            case 2:
                del(p, &n);
                display(p, n);
                break;

            case 3:
                search(p, n);
                display(p, n);
                break;

            case 4:
                reverse(p, n);
                display(p, n);
                break;

            case 5:
                display(p, n);
                break;

            case 6:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 6);

    free(p);

    return 0;
}
