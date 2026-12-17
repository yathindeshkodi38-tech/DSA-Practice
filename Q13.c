#include <stdio.h>
#include <stdlib.h>

struct Queue
{
    int *arr;
    int front, rear, size;
};

struct Priority
{
    int data;
    int priority;
};

/* CIRCULAR QUEUE */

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

/* PRIORITY QUEUE */

void insertPriority(struct Priority p[], int *n, int size)
{
    int i, key, priority;

    if(*n == size)
    {
        printf("Priority Queue is full\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &key);

    printf("Enter priority: ");
    scanf("%d", &priority);

    i = *n - 1;

    while(i >= 0 && p[i].priority > priority)
    {
        p[i + 1] = p[i];
        i--;
    }

    p[i + 1].data = key;
    p[i + 1].priority = priority;

    (*n)++;

    printf("Element inserted\n");
}

void deletePriority(struct Priority p[], int *n)
{
    int i;

    if(*n == 0)
    {
        printf("Priority Queue is empty\n");
        return;
    }

    printf("Deleted element: %d\n", p[0].data);

    for(i = 0; i < *n - 1; i++)
    {
        p[i] = p[i + 1];
    }

    (*n)--;
}

void displayPQ(struct Priority p[], int n)
{
    int i;

    if(n == 0)
    {
        printf("Priority Queue is empty\n");
        return;
    }

    printf("Priority Queue:\n");

    for(i = 0; i < n; i++)
    {
        printf("Element: %d  Priority: %d\n",
               p[i].data, p[i].priority);
    }
}

int main()
{
    struct Queue cq;
    struct Priority *pq;

    int n, count = 0, choice;

    printf("Enter queue size: ");
    scanf("%d", &n);

    if(n <= 0)
    {
        printf("Invalid queue size\n");
        return 1;
    }

    initialize(&cq, n);

    pq = (struct Priority *)malloc(n * sizeof(struct Priority));

    if(cq.arr == NULL || pq == NULL)
    {
        printf("Memory allocation failed\n");
        free(cq.arr);
        free(pq);
        return 1;
    }

    do
    {
        printf("\n--- MAIN MENU ---");
        printf("\n1. Circular Queue");
        printf("\n2. Priority Queue");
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
                printf("\n--- PRIORITY QUEUE ---");
                printf("\n1. Insert");
                printf("\n2. Delete");
                printf("\n3. Display");
                printf("\n4. Back");

                printf("\nEnter choice: ");
                scanf("%d", &choice);

                switch(choice)
                {
                    case 1:
                        insertPriority(pq, &count, n);
                        displayPQ(pq, count);
                        break;

                    case 2:
                        deletePriority(pq, &count);
                        displayPQ(pq, count);
                        break;

                    case 3:
                        displayPQ(pq, count);
                        break;

                    case 4:
                        break;

                    default:
                        printf("Invalid choice\n");
                }

            } while(choice != 4);
        }
        else if(choice != 3)
        {
            printf("Invalid choice\n");
        }

    } while(choice != 3);

    free(cq.arr);
    free(pq);

    return 0;
}
