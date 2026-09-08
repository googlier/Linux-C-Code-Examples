#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

typedef struct {
    int *elements;
    int front;
    int rear;
    int size;
} Queue;

Queue* createQueue(int capacity) {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->elements = (int*)malloc(capacity * sizeof(int));
    queue->front = 0;
    queue->rear = -1;
    queue->size = capacity;
    return queue;
}

int isFull(Queue *queue) {
    return (queue->rear + 1) % queue->size == queue->front;
}

int isEmpty(Queue *queue) {
    return queue->front == queue->rear;
}

void enqueue(Queue *queue, int item) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    queue->rear = (queue->rear + 1) % queue->size;
    queue->elements[queue->rear] = item;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = queue->elements[queue->front];
    queue->front = (queue->front + 1) % queue->size;
    return item;
}

void destroyQueue(Queue *queue) {
    free(queue->elements);
    free(queue);
}

int main() {
    srand(time(0));
    Queue *queue = createQueue(MAX_SIZE);
    for (int i = 0; i < MAX_SIZE; i++) {
        enqueue(queue, rand() % 100);
    }
    while (!isEmpty(queue)) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");
    destroyQueue(queue);
    return 0;
}