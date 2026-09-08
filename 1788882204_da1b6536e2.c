#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

void initQueue(Queue *queue) {
    queue->count = 0;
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
        exit(1);
    }
    queue->data[queue->count++] = item;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        exit(1);
    }
    return queue->data[--queue->count];
}

int main() {
    srand(time(NULL));
    Queue queue;
    initQueue(&queue);

    for (int i = 0; i < SIZE; i++) {
        enqueue(&queue, rand() % 100);
    }

    while (!isEmpty(&queue)) {
        printf("%d ", dequeue(&queue));
    }

    return 0;
}