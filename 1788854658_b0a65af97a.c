#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} Queue;

Queue* createQueue(int capacity) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->nodes = (Node*)malloc(capacity * sizeof(Node));
    queue->size = 0;
    queue->capacity = capacity;
    return queue;
}

void enqueue(Queue* queue, int value) {
    if (queue->size == queue->capacity) {
        queue->capacity *= 2;
        queue->nodes = (Node*)realloc(queue->nodes, queue->capacity * sizeof(Node));
    }
    queue->nodes[queue->size].value = value;
    queue->size++;
}

int dequeue(Queue* queue) {
    if (queue->size == 0) {
        printf("Queue is empty\n");
        exit(1);
    }
    int value = queue->nodes[0].value;
    for (int i = 1; i < queue->size; i++) {
        queue->nodes[i-1] = queue->nodes[i];
    }
    queue->size--;
    return value;
}

void freeQueue(Queue* queue) {
    free(queue->nodes);
    free(queue);
}

int main() {
    srand(time(NULL));
    int numItems = rand() % MAX_NUM + 1;
    Queue* queue = createQueue(numItems);

    for (int i = 0; i < numItems; i++) {
        enqueue(queue, rand() % MAX_NUM);
    }

    printf("Dequeued items: ");
    while (queue->size > 0) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");

    freeQueue(queue);

    return 0;
}