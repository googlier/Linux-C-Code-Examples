#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Queue;

void initQueue(Queue *queue) {
    queue->size = 0;
}

int isFull(Queue *queue) {
    return queue->size == MAX_SIZE;
}

int isEmpty(Queue *queue) {
    return queue->size == 0;
}

void enqueue(Queue *queue, int value) {
    if (!isFull(queue)) {
        queue->data[queue->size++] = value;
    }
}

int dequeue(Queue *queue) {
    if (!isEmpty(queue)) {
        return queue->data[queue->size-- - 1];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Queue queue;
    initQueue(&queue);

    for (int i = 0; i < 15; i++) {
        enqueue(&queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", dequeue(&queue));
    }

    return 0;
}