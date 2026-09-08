#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
    int capacity;
} Queue;

Queue* createQueue(int capacity) {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (int*)malloc(capacity * sizeof(int));
    queue->size = 0;
    queue->capacity = capacity;
    return queue;
}

int isFull(Queue *queue) {
    return (queue->size == queue->capacity);
}

int isEmpty(Queue *queue) {
    return (queue->size == 0);
}

void enqueue(Queue *queue, int item) {
    if (isFull(queue)) {
        queue->capacity *= 2;
        queue->data = (int*)realloc(queue->data, queue->capacity * sizeof(int));
    }
    queue->data[queue->size++] = item;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        fprintf(stderr, "Queue is empty\n");
        exit(EXIT_FAILURE);
    }
    int item = queue->data[0];
    for (int i = 0; i < queue->size - 1; i++) {
        queue->data[i] = queue->data[i + 1];
    }
    queue->size--;
    return item;
}

void destroyQueue(Queue *queue) {
    free(queue->data);
    free(queue);
}

int main() {
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    Queue *queue = createQueue(size);

    for (int i = 0; i < size; i++) {
        enqueue(queue, rand() % 100);
    }

    while (!isEmpty(queue)) {
        printf("%d ", dequeue(queue));
    }

    destroyQueue(queue);
    return 0;
}