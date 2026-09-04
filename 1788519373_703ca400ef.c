#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Queue;

void enqueue(Queue *queue, int value) {
    if (queue->size < MAX_SIZE) {
        queue->data[queue->size++] = value;
    }
}

int dequeue(Queue *queue) {
    if (queue->size > 0) {
        return queue->data[--queue->size];
    }
    return -1; // Return -1 to indicate the queue is empty
}

int main() {
    srand(time(NULL));
    Queue queue;
    queue.size = 0;

    for (int i = 0; i < 10; i++) {
        enqueue(&queue, rand() % 100);
    }

    while (queue.size > 0) {
        printf("%d ", dequeue(&queue));
    }

    return 0;
}