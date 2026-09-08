#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int front, rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->nodes = (Node*)malloc(SIZE * sizeof(Node));
    queue->front = queue->rear = -1;
    return queue;
}

int isEmpty(Queue* queue) {
    return queue->front == -1;
}

int isFull(Queue* queue) {
    return (queue->rear + 1) % SIZE == queue->front;
}

void enqueue(Queue* queue, int item) {
    if (isFull(queue)) {
        printf("Queue Overflow\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % SIZE;
    }
    queue->nodes[queue->rear].data = item;
}

int dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue Underflow\n");
        return -1;
    }
    int item = queue->nodes[queue->front].data;
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % SIZE;
    }
    return item;
}

void destroyQueue(Queue* queue) {
    free(queue->nodes);
    free(queue);
}

int main() {
    srand(time(0));
    Queue* queue = createQueue();

    for (int i = 0; i < 5; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");

    destroyQueue(queue);

    return 0;
}