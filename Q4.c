#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

void insert()
{
    struct node *newnode, *temp, *prev;
    int key;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &key);

    newnode->data = key;
    newnode->next = NULL;

    if(head == NULL || key < head->data)
    {
        newnode->next = head;
        head = newnode;
    }
    else
    {
        temp = head;
        prev = NULL;

        while(temp != NULL && temp->data < key)
        {
            prev = temp;
            temp = temp->next;
        }

        newnode->next = temp;
        prev->next = newnode;
    }

    printf("Element inserted\n");
}

void display()
{
    struct node *temp;

    if(head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    temp = head;

    printf("List: ");

    while(temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

void delpos()
{
    struct node *temp, *prev;
    int pos, i;

    printf("Enter position to delete: ");
    scanf("%d", &pos);

    if(head == NULL || pos < 1)
    {
        printf("Invalid position\n");
        return;
    }

    temp = head;

    if(pos == 1)
    {
        head = head->next;
        free(temp);
        printf("Node deleted\n");
        return;
    }

    prev = NULL;

    for(i = 1; i < pos && temp != NULL; i++)
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Invalid position\n");
        return;
    }

    prev->next = temp->next;
    free(temp);

    printf("Node deleted\n");
}

void search()
{
    struct node *temp;
    int key, pos = 1, found = 0;

    printf("Enter key to search: ");
    scanf("%d", &key);

    temp = head;

    while(temp != NULL)
    {
        if(temp->data == key)
        {
            printf("Element found at position %d\n", pos);
            found = 1;
            break;
        }

        temp = temp->next;
        pos++;
    }

    if(found == 0)
    {
        printf("Element not found\n");
    }
}

void delkey()
{
    struct node *temp, *prev;
    int key;

    printf("Enter key to delete: ");
    scanf("%d", &key);

    temp = head;
    prev = NULL;

    while(temp != NULL && temp->data != key)
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Key not found\n");
        return;
    }

    if(prev == NULL)
    {
        head = head->next;
    }
    else
    {
        prev->next = temp->next;
    }

    free(temp);

    printf("Node deleted\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n1. Insert in order");
        printf("\n2. Delete by position");
        printf("\n3. Search by key");
        printf("\n4. Delete by key");
        printf("\n5. Display");
        printf("\n6. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                insert();
                display();
                break;

            case 2:
                delpos();
                display();
                break;

            case 3:
                search();
                display();
                break;

            case 4:
                delkey();
                display();
                break;

            case 5:
                display();
                break;

            case 6:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 6);

    return 0;
}
