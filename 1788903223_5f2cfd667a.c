#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* data;
    int front, rear, size;
} Queue;

Queue* createQueue(int size) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (Node*)malloc(size * sizeof(Node));
    queue->front = queue->rear = -1;
    queue->size = size;
    return queue;
}

int isFull(Queue* queue) {
    return (queue->rear + 1) % queue->size == queue->front;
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
        queue->front = queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % queue->size;
    }
    queue->data[queue->rear].value = value;
}

int dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = queue->data[queue->front].value;
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->size;
    }
    return value;
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    Queue* queue = createQueue(size);

    for (int i = 0; i < size; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (!isEmpty(queue)) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");

    free(queue->data);
    free(queue);

    return 0;
}