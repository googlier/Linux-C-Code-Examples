#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

typedef struct {
    Array array;
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->array.size = 0;
    queue->front = queue->rear = -1;
    return queue;
}

void enqueue(Queue* queue, int value) {
    if (queue->array.size == MAX_SIZE) {
        printf("Queue is full\n");
        return;
    }
    if (queue->front == -1) {
        queue->front = queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % MAX_SIZE;
    }
    queue->array.data[queue->rear] = value;
    queue->array.size++;
}

int dequeue(Queue* queue) {
    if (queue->array.size == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = queue->array.data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % MAX_SIZE;
    }
    queue->array.size--;
    return value;
}

int main() {
    srand(time(0));
    Queue* queue = createQueue();
    for (int i = 0; i < 5; i++) {
        enqueue(queue, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(queue));
    printf("Dequeued: %d\n", dequeue(queue));
    return 0;
}