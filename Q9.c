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

void delfront()
{
    struct node *temp;

    if(head->next == head)
    {
        printf("List is empty\n");
        return;
    }

    temp = head->next;

    head->next = temp->next;
    temp->next->prev = head;

    free(temp);

    printf("First node deleted\n");
}

void delrear()
{
    struct node *temp;

    if(head->prev == head)
    {
        printf("List is empty\n");
        return;
    }

    temp = head->prev;

    head->prev = temp->prev;
    temp->prev->next = head;

    free(temp);

    printf("Last node deleted\n");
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

int main()
{
    int choice;

    initialize();

    do
    {
        printf("\n1. Insert in order");
        printf("\n2. Delete from rear");
        printf("\n3. Delete from front");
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
                delrear();
                display();
                break;

            case 3:
                delfront();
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
