#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
} Queue;

Queue* createQueue(int size) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (Data*)malloc(size * sizeof(Data));
    queue->size = size;
    return queue;
}

void enqueue(Queue* queue, Data data) {
    queue->data[queue->size - 1] = data;
}

Data dequeue(Queue* queue) {
    Data data = queue->data[0];
    for (int i = 1; i < queue->size; i++) {
        queue->data[i - 1] = queue->data[i];
    }
    return data;
}

void freeQueue(Queue* queue) {
    free(queue->data);
    free(queue);
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    Queue* queue = createQueue(size);
    for (int i = 0; i < size; i++) {
        Data data = {rand() % 100};
        enqueue(queue, data);
    }
    printf("Dequeued value: %d\n", dequeue(queue).value);
    freeQueue(queue);
    return 0;
}