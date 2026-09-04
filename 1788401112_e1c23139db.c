#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* data;
    int front, rear, size;
} Queue;

Queue* createQueue(int size) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (Node*)malloc(size * sizeof(Node));
    queue->front = queue->rear = -1;
    queue->size = size;
    return queue;
}

int isEmpty(Queue* queue) {
    return queue->front == -1;
}

int isFull(Queue* queue) {
    return (queue->rear + 1) % queue->size == queue->front;
}

void enqueue(Queue* queue, Node item) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % queue->size;
    }
    queue->data[queue->rear] = item;
}

Node dequeue(Queue* queue) {
    Node item;
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        item.value = -1;
        return item;
    }
    item = queue->data[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->size;
    }
    return item;
}

int main() {
    Queue* queue = createQueue(5);
    Node item1 = {10};
    Node item2 = {20};
    enqueue(queue, item1);
    enqueue(queue, item2);
    Node item3 = dequeue(queue);
    printf("Dequeued item: %d\n", item3.value);
    Node item4 = dequeue(queue);
    printf("Dequeued item: %d\n", item4.value);
    enqueue(queue, item3);
    enqueue(queue, item4);
    return 0;
}