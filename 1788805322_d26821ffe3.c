#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int count;
} Queue;

Queue* create_queue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->nodes = (Node*)malloc(sizeof(Node) * ARRAY_SIZE);
    queue->count = 0;
    return queue;
}

void enqueue(Queue* queue, int value) {
    if (queue->count < ARRAY_SIZE) {
        queue->nodes[queue->count].data = value;
        queue->count++;
    }
}

int dequeue(Queue* queue) {
    if (queue->count > 0) {
        int value = queue->nodes[0].data;
        for (int i = 0; i < queue->count - 1; i++) {
            queue->nodes[i] = queue->nodes[i + 1];
        }
        queue->count--;
        return value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Queue* queue = create_queue();
    
    for (int i = 0; i < 10; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (queue->count > 0) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");

    free(queue->nodes);
    free(queue);

    return 0;
}