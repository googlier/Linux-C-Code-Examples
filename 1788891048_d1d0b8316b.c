#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} Array;

typedef struct {
    Array array;
    int front;
    int rear;
} Queue;

void initQueue(Queue* queue, int size) {
    queue->array.data = (int*)malloc(size * sizeof(int));
    queue->array.size = size;
    queue->front = -1;
    queue->rear = -1;
}

int isFull(Queue* queue) {
    return (queue->rear + 1) % queue->array.size == queue->front;
}

int isEmpty(Queue* queue) {
    return queue->front == -1;
}

void enqueue(Queue* queue, int value) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = 0;
    }
    queue->rear = (queue->rear + 1) % queue->array.size;
    queue->array.data[queue->rear] = value;
}

int dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = queue->array.data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->array.size;
    }
    return value;
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    Queue queue;
    initQueue(&queue, size);

    for (int i = 0; i < size; i++) {
        enqueue(&queue, rand() % 100);
    }

    printf("Dequeued: %d\n", dequeue(&queue));

    free(queue.array.data);
    return 0;
}