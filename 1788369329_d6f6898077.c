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

void enqueue(Queue* queue, int item) {
    if (queue->count < SIZE) {
        queue->data[queue->count++] = item;
    }
}

int dequeue(Queue* queue) {
    if (queue->count > 0) {
        int item = queue->data[0];
        for (int i = 1; i < queue->count; i++) {
            queue->data[i - 1] = queue->data[i];
        }
        queue->count--;
        return item;
    }
    return -1;
}

int isEmpty(Queue* queue) {
    return queue->count == 0;
}

void freeQueue(Queue* queue) {
    free(queue);
}

int main() {
    srand(time(NULL));

    Queue* queue = createQueue();

    for (int i = 0; i < 5; i++) {
        enqueue(queue, rand() % 100);
    }

    while (!isEmpty(queue)) {
        printf("%d ", dequeue(queue));
    }

    freeQueue(queue);

    return 0;
}