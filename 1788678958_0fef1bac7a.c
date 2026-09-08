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
    queue->front = 0;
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
    queue->rear = (queue->rear + 1) % SIZE;
    queue->data[queue->rear] = item;
    queue->count++;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = queue->data[queue->front];
    queue->front = (queue->front + 1) % SIZE;
    queue->count--;
    return item;
}

void freeQueue(Queue *queue) {
    free(queue->data);
    free(queue);
}

int main() {
    srand(time(NULL));
    Queue *queue = createQueue();
    for (int i = 0; i < 5; i++) {
        enqueue(queue, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(queue));
    freeQueue(queue);
    return 0;
}