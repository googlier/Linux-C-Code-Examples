#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* elements;
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->elements = (Node*)malloc(SIZE * sizeof(Node));
    queue->front = -1;
    queue->rear = -1;
    return queue;
}

void enqueue(Queue* queue, int value) {
    if (queue->rear == SIZE - 1) {
        printf("Queue is full\n");
        return;
    }
    if (queue->front == -1) {
        queue->front = 0;
    }
    queue->elements[++queue->rear].data = value;
}

int dequeue(Queue* queue) {
    if (queue->front == -1) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = queue->elements[queue->front].data;
    if (queue->front == queue->rear) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front++;
    }
    return value;
}

void destroyQueue(Queue* queue) {
    free(queue->elements);
    free(queue);
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();

    for (int i = 0; i < 10; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (queue->front != -1) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");

    destroyQueue(queue);
    return 0;
}