#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node* elements;
    int front;
    int rear;
    int size;
} Queue;

Queue* createQueue(int size) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->elements = (Node*)malloc(size * sizeof(Node));
    queue->front = -1;
    queue->rear = -1;
    queue->size = size;
    return queue;
}

void enqueue(Queue* queue, int data) {
    if (queue->rear == queue->size - 1) {
        printf("Queue is full\n");
        return;
    }
    if (queue->front == -1) {
        queue->front = 0;
    }
    queue->rear++;
    queue->elements[queue->rear].data = data;
}

int dequeue(Queue* queue) {
    if (queue->front == -1) {
        printf("Queue is empty\n");
        return -1;
    }
    int data = queue->elements[queue->front].data;
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front++;
    }
    return data;
}

int main() {
    srand(time(0));
    Queue* queue = createQueue(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (queue->front != -1) {
        printf("%d ", dequeue(queue));
    }

    free(queue->elements);
    free(queue);

    return 0;
}