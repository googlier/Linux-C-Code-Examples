#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = -1;
    queue->rear = -1;
    return queue;
}

int isEmpty(Queue* queue) {
    return queue->front == -1;
}

int isFull(Queue* queue) {
    return (queue->rear + 1) % ARRAY_SIZE == queue->front;
}

void enqueue(Queue* queue, int value) {
    if (isFull(queue)) {
        printf("Queue is full!\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = 0;
    }
    queue->rear = (queue->rear + 1) % ARRAY_SIZE;
    queue->data[queue->rear] = value;
}

int dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return -1;
    }
    int value = queue->data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = -1;
        queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % ARRAY_SIZE;
    }
    return value;
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();
    int operations = 10 + rand() % 10;

    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0) {
            int value = rand() % 100;
            enqueue(queue, value);
            printf("Enqueued: %d\n", value);
        } else {
            int value = dequeue(queue);
            if (value != -1) {
                printf("Dequeued: %d\n", value);
            }
        }
    }

    free(queue);
    return 0;
}