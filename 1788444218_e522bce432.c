#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int front, rear, size;
} Queue;

Queue* createQueue(int size) {
    Queue *q = (Queue*) malloc(sizeof(Queue));
    q->data = (int*) malloc(size * sizeof(int));
    q->front = q->rear = -1;
    q->size = size;
    return q;
}

int isEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, int value) {
    if (isEmpty(q) || q->rear == q->size - 1) {
        printf("Queue Overflow\n");
        return;
    }
    if (q->front == -1)
        q->front = 0;
    q->rear++;
    q->data[q->rear] = value;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }
    int item = q->data[q->front];
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front++;
    return item;
}

void destroyQueue(Queue *q) {
    free(q->data);
    free(q);
}

int main() {
    Queue *q = createQueue(MAX_SIZE);
    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    printf("Dequeued: %d\n", dequeue(q));
    printf("Dequeued: %d\n", dequeue(q));
    printf("Dequeued: %d\n", dequeue(q));
    destroyQueue(q);
    return 0;
}