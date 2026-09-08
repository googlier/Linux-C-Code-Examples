#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node *nodes;
    int front, rear, size;
} Queue;

Queue* createQueue() {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->nodes = (Node*)malloc(SIZE * sizeof(Node));
    queue->front = queue->rear = -1;
    queue->size = 0;
    return queue;
}

int isFull(Queue *queue) {
    return queue->size == SIZE;
}

int isEmpty(Queue *queue) {
    return queue->size == 0;
}

void enqueue(Queue *queue, int value) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    queue->rear = (queue->rear + 1) % SIZE;
    queue->nodes[queue->rear].value = value;
    queue->size++;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = queue->nodes[queue->front].value;
    queue->front = (queue->front + 1) % SIZE;
    queue->size--;
    return value;
}

int main() {
    srand(time(NULL));
    Queue *queue = createQueue();
    
    for (int i = 0; i < SIZE; i++) {
        enqueue(queue, rand() % 100);
    }
    
    while (!isEmpty(queue)) {
        printf("%d ", dequeue(queue));
    }
    
    free(queue->nodes);
    free(queue);
    
    return 0;
}