#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int front;
    int rear;
    int count;
} Queue;

Queue* createQueue() {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (int*)malloc(SIZE * sizeof(int));
    queue->front = -1;
    queue->rear = -1;
    queue->count = 0;
    return queue;
}

int isFull(Queue *queue) {
    return queue->count == SIZE;
}

int isEmpty(Queue *queue) {
    return queue->count == 0;
}

void enqueue(Queue *queue, int item) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = 0;
    }
    queue->rear = (queue->rear + 1) % SIZE;
    queue->data[queue->rear] = item;
    queue->count++;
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
        queue->front = (queue->front + 1) % SIZE;
    }
    queue->count--;
    return item;
}

int main() {
    srand(time(0));
    Queue *queue = createQueue();
    for (int i = 0; i < 15; i++) {
        enqueue(queue, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(queue));
    printf("Dequeued: %d\n", dequeue(queue));
    return 0;
}