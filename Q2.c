#include <stdio.h>
#include <stdlib.h>

void read(int *p, int n)
{
    int i;

    printf("Enter array elements:\n");

    for(i = 0; i < n; i++)
        scanf("%d", &p[i]);
}

void display(int *p, int n)
{
    int i;

    printf("Array elements: ");

    for(i = 0; i < n; i++)
        printf("%d ", p[i]);

    printf("\n");
}

void insert(int **p, int *n)
{
    int i, pos, key;
    int *temp;

    printf("Enter position and value: ");
    scanf("%d%d", &pos, &key);

    if(pos < 1 || pos > *n + 1)
    {
        printf("Invalid position\n");
        return;
    }

    temp = (int *)realloc(*p, (*n + 1) * sizeof(int));

    if(temp == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    *p = temp;

    for(i = *n; i >= pos; i--)
        (*p)[i] = (*p)[i - 1];

    (*p)[pos - 1] = key;

    (*n)++;
}

void del(int *p, int *n)
{
    int i, j, key, found = 0;

    printf("Enter key to delete: ");
    scanf("%d", &key);

    for(i = 0; i < *n; i++)
    {
        if(p[i] == key)
        {
            found = 1;
            break;
        }
    }

    if(found)
    {
        for(j = i; j < *n - 1; j++)
        {
            p[j] = p[j + 1];
        }

        (*n)--;

        printf("Element deleted\n");
    }
    else
    {
        printf("Key not found\n");
    }
}

void search(int *p, int n)
{
    int pos;

    printf("Enter position: ");
    scanf("%d", &pos);

    if(pos >= 1 && pos <= n)
        printf("Element = %d\n", p[pos - 1]);
    else
        printf("Invalid position\n");
}

void reverse(int *p, int n)
{
    int i, temp;

    for(i = 0; i < n / 2; i++)
    {
        temp = p[i];
        p[i] = p[n - i - 1];
        p[n - i - 1] = temp;
    }
}

int main()
{
    int *p, n, choice;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if(n <= 0)
        return 0;

    p = (int *)malloc(n * sizeof(int));

    if(p == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    read(p, n);

    do
    {
        printf("\n----- MENU -----\n");
        printf("1. Insert by Position\n");
        printf("2. Delete by Key\n");
        printf("3. Search by Position\n");
        printf("4. Reverse Array\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                insert(&p, &n);
                break;

            case 2:
                del(p, &n);
                break;

            case 3:
                search(p, n);
                break;

            case 4:
                reverse(p, n);
                break;

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

        if(choice >= 1 && choice <= 4)
            display(p, n);

    } while(choice != 5);

    free(p);

    return 0;
}
