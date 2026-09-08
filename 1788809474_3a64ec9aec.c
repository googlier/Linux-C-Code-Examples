#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->size = 0;
    return queue;
}

void enqueue(Queue* queue, int item) {
    if (queue->size < MAX_SIZE) {
        queue->data[queue->size++] = item;
    }
}

int dequeue(Queue* queue) {
    if (queue->size > 0) {
        int item = queue->data[0];
        for (int i = 0; i < queue->size - 1; i++) {
            queue->data[i] = queue->data[i + 1];
        }
        queue->size--;
        return item;
    }
    return -1;
}

int main() {
    Queue* queue = createQueue();
    enqueue(queue, 10);
    enqueue(queue, 20);
    enqueue(queue, 30);
    printf("%d\n", dequeue(queue)); // Output: 10
    printf("%d\n", dequeue(queue)); // Output: 20
    printf("%d\n", dequeue(queue)); // Output: 30
    printf("%d\n", dequeue(queue)); // Output: -1 (empty queue)
    free(queue);
    return 0;
}