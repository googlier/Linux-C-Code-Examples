#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (int*)malloc(SIZE * sizeof(int));
    queue->front = -1;
    queue->rear = -1;
    return queue;
}

int isEmpty(Queue *queue) {
    return queue->front == -1;
}

int isFull(Queue *queue) {
    return (queue->rear + 1) % SIZE == queue->front;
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
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = queue->data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % SIZE;
    }
    return item;
}

void destroyQueue(Queue *queue) {
    free(queue->data);
    free(queue);
}

int main() {
    srand(time(NULL));
    Queue *queue = createQueue();
    for (int i = 0; i < 15; i++) {
        enqueue(queue, rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        printf("%d ", dequeue(queue));
    }
    destroyQueue(queue);
    return 0;
}