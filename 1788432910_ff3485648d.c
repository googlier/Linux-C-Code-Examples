#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int front, rear;
    int size;
} Queue;

Queue* createQueue(int size) {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (int*)malloc(size * sizeof(int));
    queue->front = queue->rear = -1;
    queue->size = size;
    return queue;
}

void enqueue(Queue *queue, int item) {
    if (queue->rear == queue->size - 1) {
        printf("Queue is full\n");
        return;
    }
    if (queue->front == -1)
        queue->front = 0;
    queue->rear = (queue->rear + 1) % queue->size;
    queue->data[queue->rear] = item;
}

int dequeue(Queue *queue) {
    int item;
    if (queue->front == -1) {
        printf("Queue is empty\n");
        return -1;
    }
    item = queue->data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->size;
    }
    return item;
}

int main() {
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    Queue *queue = createQueue(size);

    for (int i = 0; i < size; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", dequeue(queue));
    }

    free(queue->data);
    free(queue);

    return 0;
}