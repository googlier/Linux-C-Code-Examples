#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int count;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->count = 0;
    return queue;
}

void enqueue(Queue* queue, int value) {
    if (queue->count < SIZE) {
        queue->data[queue->count++] = value;
    }
}

int dequeue(Queue* queue) {
    if (queue->count > 0) {
        int value = queue->data[0];
        for (int i = 0; i < queue->count - 1; i++) {
            queue->data[i] = queue->data[i + 1];
        }
        queue->count--;
        return value;
    }
    return -1;
}

int main() {
    srand(time(0));
    Queue* queue = createQueue();
    for (int i = 0; i < 10; i++) {
        enqueue(queue, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(queue));
    printf("Dequeued: %d\n", dequeue(queue));
    free(queue);
    return 0;
}