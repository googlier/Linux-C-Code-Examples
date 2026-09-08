#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->size = 0;
    return queue;
}

void enqueue(Queue* queue, int value) {
    queue->data[queue->size++] = value;
}

int dequeue(Queue* queue) {
    if (queue->size == 0) {
        return -1;
    }
    return queue->data[--queue->size];
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();
    for (int i = 0; i < 10; i++) {
        enqueue(queue, rand() % 100);
    }
    while (queue->size > 0) {
        printf("%d ", dequeue(queue));
    }
    free(queue);
    return 0;
}