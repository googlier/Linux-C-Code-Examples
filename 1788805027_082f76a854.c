#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* elements;
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->elements = (Node*)malloc(SIZE * sizeof(Node));
    queue->front = -1;
    queue->rear = -1;
    return queue;
}

int isFull(Queue* queue) {
    return (queue->rear + 1) % SIZE == queue->front;
}

int isEmpty(Queue* queue) {
    return queue->front == -1;
}

void enqueue(Queue* queue, Node value) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % SIZE;
    }
    queue->elements[queue->rear] = value;
}

Node dequeue(Queue* queue) {
    Node value;
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        value.data = -1;
        return value;
    }
    value = queue->elements[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % SIZE;
    }
    return value;
}

int main() {
    srand(time(0));
    Queue* queue = createQueue();
    Node value;

    for (int i = 0; i < 5; i++) {
        value.data = rand() % 100;
        enqueue(queue, value);
        printf("Enqueued: %d\n", value.data);
    }

    for (int i = 0; i < 3; i++) {
        value = dequeue(queue);
        printf("Dequeued: %d\n", value.data);
    }

    return 0;
}