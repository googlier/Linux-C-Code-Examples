#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->nodes = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    queue->size = 0;
    queue->capacity = ARRAY_SIZE;
    return queue;
}

void enqueue(Queue* queue, int value) {
    if (queue->size == queue->capacity) {
        queue->nodes = (Node*)realloc(queue->nodes, queue->capacity * 2 * sizeof(Node));
        queue->capacity *= 2;
    }
    queue->nodes[queue->size].value = value;
    queue->size++;
}

int dequeue(Queue* queue) {
    if (queue->size == 0) {
        return -1;
    }
    int value = queue->nodes[0].value;
    for (int i = 1; i < queue->size; i++) {
        queue->nodes[i - 1] = queue->nodes[i];
    }
    queue->size--;
    return value;
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();

    for (int i = 0; i < 1000; i++) {
        enqueue(queue, rand() % 1000);
    }

    while (queue->size > 0) {
        printf("%d ", dequeue(queue));
    }

    free(queue->nodes);
    free(queue);

    return 0;
}