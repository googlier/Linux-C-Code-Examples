#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
    int front;
    int rear;
} Queue;

Queue* createQueue(int size) {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (int*)malloc(size * sizeof(int));
    queue->size = size;
    queue->front = -1;
    queue->rear = -1;
    return queue;
}

int isFull(Queue *queue) {
    return (queue->rear + 1) % queue->size == queue->front;
}

int isEmpty(Queue *queue) {
    return queue->front == -1;
}

void enqueue(Queue *queue, int item) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = 0;
    }
    queue->rear = (queue->rear + 1) % queue->size;
    queue->data[queue->rear] = item;
}

int dequeue(Queue *queue) {
    int item;
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    item = queue->data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->size;
    }
    return item;
}

void printQueue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return;
    }
    int i = queue->front;
    do {
        printf("%d ", queue->data[i]);
        i = (i + 1) % queue->size;
    } while (i != (queue->rear + 1) % queue->size);
    printf("\n");
}

int main() {
    srand(time(0));
    Queue *queue = createQueue(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        enqueue(queue, rand() % 100);
    }
    printQueue(queue);
    for (int i = 0; i < ARRAY_SIZE / 2; i++) {
        dequeue(queue);
    }
    printQueue(queue);
    free(queue->data);
    free(queue);
    return 0;
}