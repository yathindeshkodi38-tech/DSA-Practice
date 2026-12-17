#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};

struct node *head;

void initialize()
{
    head = (struct node *)malloc(sizeof(struct node));

    head->next = head;
    head->prev = head;
}

void insert()
{
    struct node *newnode, *temp;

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

    temp = head->next;

    while(temp != head && temp->data < key)
    {
        temp = temp->next;
    }

    newnode->next = temp;
    newnode->prev = temp->prev;

    temp->prev->next = newnode;
    temp->prev = newnode;

    printf("Element inserted\n");
}

void display()
{
    struct node *temp;

    if(head->next == head)
    {
        printf("List is empty\n");
        return;
    }

    temp = head->next;

    printf("List: ");

    while(temp != head)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

void delpos()
{
    struct node *temp;
    int pos, i;

    printf("Enter position to delete: ");
    scanf("%d", &pos);

    if(pos < 1 || head->next == head)
    {
        printf("Invalid position\n");
        return;
    }

    temp = head->next;

    for(i = 1; i < pos && temp != head; i++)
    {
        temp = temp->next;
    }

    if(temp == head)
    {
        printf("Invalid position\n");
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;

    free(temp);

    printf("Node deleted\n");
}

void delkey()
{
    struct node *temp;
    int key;

    printf("Enter key to delete: ");
    scanf("%d", &key);

    temp = head->next;

    while(temp != head && temp->data != key)
    {
        temp = temp->next;
    }

    if(temp == head)
    {
        printf("Key not found\n");
        return;
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;

    free(temp);

    printf("Node deleted\n");
}

void search()
{
    struct node *temp;
    int pos, i;

    printf("Enter position to search: ");
    scanf("%d", &pos);

    if(pos < 1)
    {
        printf("Invalid position\n");
        return;
    }

    temp = head->next;

    for(i = 1; i < pos && temp != head; i++)
    {
        temp = temp->next;
    }

    if(temp == head)
    {
        printf("Invalid position\n");
    }
    else
    {
        printf("Element at position %d is %d\n", pos, temp->data);
    }
}

int main()
{
    int choice;

    initialize();

    do
    {
        printf("\n1. Insert in order");
        printf("\n2. Delete by position");
        printf("\n3. Delete by key");
        printf("\n4. Search by position");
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
                delkey();
                display();
                break;

            case 4:
                search();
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

    while(head->next != head)
    {
        struct node *temp = head->next;
        head->next = temp->next;
        free(temp);
    }

    free(head);

    return 0;
}
