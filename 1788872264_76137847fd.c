#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int front, rear, capacity;
} Queue;

Queue* createQueue(int capacity) {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->capacity = capacity;
    queue->front = queue->rear = -1;
    queue->elements = (Element*)malloc(queue->capacity * sizeof(Element));
    return queue;
}

int isFull(Queue *queue) {
    return ((queue->rear + 1) % queue->capacity == queue->front);
}

int isEmpty(Queue *queue) {
    return (queue->front == -1);
}

void enqueue(Queue *queue, int item) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % queue->capacity;
    }
    queue->elements[queue->rear].value = item;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = queue->elements[queue->front].value;
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->capacity;
    }
    return item;
}

int main() {
    srand(time(0));
    Queue *queue = createQueue(SIZE);

    for (int i = 0; i < SIZE; i++) {
        enqueue(queue, rand() % 100);
    }

    while (!isEmpty(queue)) {
        printf("%d ", dequeue(queue));
    }

    free(queue->elements);
    free(queue);

    return 0;
}