#include <stdio.h>
#include <stdlib.h>

struct Queue
{
    int *arr;
    int front, rear, size;
};

void initialize(struct Queue *q, int n)
{
    q->arr = (int *)malloc(n * sizeof(int));
    q->front = -1;
    q->rear = -1;
    q->size = n;
}

int isEmpty(struct Queue *q)
{
    return q->front == -1;
}

int isFull(struct Queue *q)
{
    return (q->rear + 1) % q->size == q->front;
}

/* CIRCULAR QUEUE */

void enqueue(struct Queue *q)
{
    int key;

    if(isFull(q))
    {
        printf("Circular Queue is full\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &key);

    if(isEmpty(q))
    {
        q->front = 0;
        q->rear = 0;
    }
    else
    {
        q->rear = (q->rear + 1) % q->size;
    }

    q->arr[q->rear] = key;

    printf("Element inserted\n");
}

void dequeue(struct Queue *q)
{
    if(isEmpty(q))
    {
        printf("Circular Queue is empty\n");
        return;
    }

    printf("Deleted element: %d\n", q->arr[q->front]);

    if(q->front == q->rear)
    {
        q->front = -1;
        q->rear = -1;
    }
    else
    {
        q->front = (q->front + 1) % q->size;
    }
}

void displayCQ(struct Queue *q)
{
    int i;

    if(isEmpty(q))
    {
        printf("Circular Queue is empty\n");
        return;
    }

    printf("Circular Queue: ");

    i = q->front;

    while(1)
    {
        printf("%d ", q->arr[i]);

        if(i == q->rear)
            break;

        i = (i + 1) % q->size;
    }

    printf("\n");
}

/* DOUBLE ENDED QUEUE */

void insertfront(struct Queue *q)
{
    int key;

    if(isFull(q))
    {
        printf("Deque is full\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &key);

    if(isEmpty(q))
    {
        q->front = 0;
        q->rear = 0;
    }
    else
    {
        q->front = (q->front - 1 + q->size) % q->size;
    }

    q->arr[q->front] = key;

    printf("Element inserted at front\n");
}

void insertrear(struct Queue *q)
{
    int key;

    if(isFull(q))
    {
        printf("Deque is full\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &key);

    if(isEmpty(q))
    {
        q->front = 0;
        q->rear = 0;
    }
    else
    {
        q->rear = (q->rear + 1) % q->size;
    }

    q->arr[q->rear] = key;

    printf("Element inserted at rear\n");
}

void deletefront(struct Queue *q)
{
    if(isEmpty(q))
    {
        printf("Deque is empty\n");
        return;
    }

    printf("Deleted element: %d\n", q->arr[q->front]);

    if(q->front == q->rear)
    {
        q->front = -1;
        q->rear = -1;
    }
    else
    {
        q->front = (q->front + 1) % q->size;
    }
}

void deleterear(struct Queue *q)
{
    if(isEmpty(q))
    {
        printf("Deque is empty\n");
        return;
    }

    printf("Deleted element: %d\n", q->arr[q->rear]);

    if(q->front == q->rear)
    {
        q->front = -1;
        q->rear = -1;
    }
    else
    {
        q->rear = (q->rear - 1 + q->size) % q->size;
    }
}

void displayDQ(struct Queue *q)
{
    int i;

    if(isEmpty(q))
    {
        printf("Deque is empty\n");
        return;
    }

    printf("Deque: ");

    i = q->front;

    while(1)
    {
        printf("%d ", q->arr[i]);

        if(i == q->rear)
            break;

        i = (i + 1) % q->size;
    }

    printf("\n");
}

int main()
{
    struct Queue cq, dq;
    int n, choice;

    printf("Enter queue size: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Invalid queue size\n");
        return 1;
    }

    initialize(&cq, n);
    initialize(&dq, n);

    if(cq.arr == NULL || dq.arr == NULL)
    {
        printf("Memory allocation failed\n");
        free(cq.arr);
        free(dq.arr);
        return 1;
    }

    do
    {
        printf("\n--- MAIN MENU ---");
        printf("\n1. Circular Queue");
        printf("\n2. Double Ended Queue");
        printf("\n3. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if(choice == 1)
        {
            do
            {
                printf("\n--- CIRCULAR QUEUE ---");
                printf("\n1. Enqueue");
                printf("\n2. Dequeue");
                printf("\n3. Display");
                printf("\n4. Back");

                printf("\nEnter choice: ");
                scanf("%d", &choice);

                switch(choice)
                {
                    case 1:
                        enqueue(&cq);
                        displayCQ(&cq);
                        break;

                    case 2:
                        dequeue(&cq);
                        displayCQ(&cq);
                        break;

                    case 3:
                        displayCQ(&cq);
                        break;

                    case 4:
                        break;

                    default:
                        printf("Invalid choice\n");
                }

            } while(choice != 4);
        }
        else if(choice == 2)
        {
            do
            {
                printf("\n--- DOUBLE ENDED QUEUE ---");
                printf("\n1. Insert Front");
                printf("\n2. Insert Rear");
                printf("\n3. Delete Front");
                printf("\n4. Delete Rear");
                printf("\n5. Display");
                printf("\n6. Back");

                printf("\nEnter choice: ");
                scanf("%d", &choice);

                switch(choice)
                {
                    case 1:
                        insertfront(&dq);
                        displayDQ(&dq);
                        break;

                    case 2:
                        insertrear(&dq);
                        displayDQ(&dq);
                        break;

                    case 3:
                        deletefront(&dq);
                        displayDQ(&dq);
                        break;

                    case 4:
                        deleterear(&dq);
                        displayDQ(&dq);
                        break;

                    case 5:
                        displayDQ(&dq);
                        break;

                    case 6:
                        break;

                    default:
                        printf("Invalid choice\n");
                }

            } while(choice != 6);
        }
        else if(choice != 3)
        {
            printf("Invalid choice\n");
        }

    } while(choice != 3);

    free(cq.arr);
    free(dq.arr);

    return 0;
}
