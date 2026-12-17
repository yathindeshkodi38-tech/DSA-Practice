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

void insertfront()
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &newnode->data);

    newnode->next = head->next;
    newnode->prev = head;

    head->next->prev = newnode;
    head->next = newnode;

    printf("Element inserted at front\n");
}

void insertrear()
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if(newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &newnode->data);

    newnode->prev = head->prev;
    newnode->next = head;

    head->prev->next = newnode;
    head->prev = newnode;

    printf("Element inserted at rear\n");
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

void search()
{
    struct node *temp;
    int key, pos = 1, found = 0;

    printf("Enter key to search: ");
    scanf("%d", &key);

    temp = head->next;

    while(temp != head)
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
        printf("\n1. Insert at front");
        printf("\n2. Insert at rear");
        printf("\n3. Delete by position");
        printf("\n4. Search by key");
        printf("\n5. Display");
        printf("\n6. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                insertfront();
                display();
                break;

            case 2:
                insertrear();
                display();
                break;

            case 3:
                delpos();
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
