#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->count = 0;
    return queue;
}

int isEmpty(Queue* queue) {
    return queue->count == 0;
}

void enqueue(Queue* queue, int item) {
    if (queue->count < SIZE) {
        queue->data[queue->count++] = item;
    } else {
        printf("Queue is full\n");
    }
}

int dequeue(Queue* queue) {
    if (!isEmpty(queue)) {
        return queue->data[--queue->count];
    } else {
        printf("Queue is empty\n");
        return -1;
    }
}

void freeQueue(Queue* queue) {
    free(queue);
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();

    for (int i = 0; i < 15; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued items: ");
    while (!isEmpty(queue)) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");

    freeQueue(queue);
    return 0;
}