#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int front;
    int rear;
    int count;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->nodes = (Node*)malloc(SIZE * sizeof(Node));
    queue->front = -1;
    queue->rear = -1;
    queue->count = 0;
    return queue;
}

void enqueue(Queue* queue, int data) {
    if (queue->count == SIZE) {
        printf("Queue is full\n");
        return;
    }
    if (queue->front == -1) {
        queue->front = 0;
    }
    queue->rear = (queue->rear + 1) % SIZE;
    queue->nodes[queue->rear].data = data;
    queue->count++;
}

int dequeue(Queue* queue) {
    if (queue->count == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int data = queue->nodes[queue->front].data;
    queue->front = (queue->front + 1) % SIZE;
    queue->count--;
    if (queue->count == 0) {
        queue->front = queue->rear = -1;
    }
    return data;
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();
    for (int i = 0; i < 15; i++) {
        enqueue(queue, rand() % 100);
    }
    printf("Dequeued elements: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", dequeue(queue));
    }
    free(queue->nodes);
    free(queue);
    return 0;
}