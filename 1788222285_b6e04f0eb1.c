#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

typedef struct {
    Array* array;
    int front;
    int rear;
    int capacity;
} Queue;

Queue* createQueue(int capacity) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->array = (Array*)malloc(sizeof(Array));
    queue->array->size = 0;
    queue->front = queue->rear = -1;
    queue->capacity = capacity;
    return queue;
}

int isFull(Queue* queue) {
    return ((queue->rear + 1) % queue->capacity == queue->front);
}

int isEmpty(Queue* queue) {
    return (queue->front == -1);
}

void enqueue(Queue* queue, int item) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = 0;
    }
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->array->data[queue->rear] = item;
    queue->array->size++;
}

int dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = queue->array->data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->capacity;
    }
    queue->array->size--;
    return item;
}

int main() {
    srand(time(0));
    int capacity = rand() % 10 + 1;
    Queue* queue = createQueue(capacity);

    for (int i = 0; i < 5; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (!isEmpty(queue)) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");

    free(queue->array);
    free(queue);

    return 0;
}