#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Queue
{
    struct Node *front;
    struct Node *rear;
};

void initialize_queue(struct Queue *queue)
{
    queue->front = NULL;
    queue->rear = NULL;
}

int enqueue(struct Queue *queue, int value)
{
    struct Node *node = malloc(sizeof *node);

    if (node == NULL)
    {
        return 0;
    }

    node->data = value;
    node->next = NULL;

    if (queue->rear == NULL)
    {
        queue->front = node;
    }
    else
    {
        queue->rear->next = node;
    }

    queue->rear = node;
    return 1;
}

int dequeue(struct Queue *queue, int *value)
{
    if (queue->front == NULL)
    {
        return 0;
    }

    struct Node *removed = queue->front;
    *value = removed->data;
    queue->front = removed->next;

    if (queue->front == NULL)
    {
        queue->rear = NULL;
    }

    free(removed);
    return 1;
}

int peek_front(const struct Queue *queue, int *value)
{
    if (queue->front == NULL)
    {
        return 0;
    }

    *value = queue->front->data;
    return 1;
}

void clear_queue(struct Queue *queue)
{
    int ignored;

    while (dequeue(queue, &ignored))
    {
        /* dequeue releases each node */
    }
}

int main(void)
{
    struct Queue queue;
    int value;

    initialize_queue(&queue);

    if (!enqueue(&queue, 10) ||
        !enqueue(&queue, 20) ||
        !enqueue(&queue, 30))
    {
        fprintf(stderr, "Memory allocation failed.\n");
        clear_queue(&queue);
        return 1;
    }

    if (peek_front(&queue, &value))
    {
        printf("Front: %d\n", value);
    }

    while (dequeue(&queue, &value))
    {
        printf("Dequeued: %d\n", value);
    }

    clear_queue(&queue);
    return 0;
}
