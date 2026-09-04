#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int front;
    int rear;
} Queue;

void initializeQueue(Queue *queue) {
    queue->front = -1;
    queue->rear = -1;
}

int isFull(Queue *queue) {
    return (queue->rear + 1) % MAX == queue->front;
}

int isEmpty(Queue *queue) {
    return queue->front == -1;
}

void enqueue(Queue *queue, int value) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = 0;
    }
    queue->rear = (queue->rear + 1) % MAX;
    queue->data[queue->rear] = value;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = queue->data[queue->front];
    if (queue->front == queue->rear) {
        initializeQueue(queue);
    } else {
        queue->front = (queue->front + 1) % MAX;
    }
    return value;
}

void printQueue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return;
    }
    for (int i = queue->front; i != queue->rear; i = (i + 1) % MAX) {
        printf("%d ", queue->data[i]);
    }
    printf("%d\n", queue->data[queue->rear]);
}

int main() {
    Queue queue;
    initializeQueue(&queue);

    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        enqueue(&queue, rand() % 100);
    }

    printQueue(&queue);

    while (!isEmpty(&queue)) {
        printf("Dequeued: %d\n", dequeue(&queue));
    }

    return 0;
}