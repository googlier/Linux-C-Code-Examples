#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *data;
    int front, rear, size;
} Queue;

Queue* createQueue(int size) {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (Node*)malloc(size * sizeof(Node));
    queue->front = queue->rear = -1;
    queue->size = size;
    return queue;
}

void enqueue(Queue *queue, Node item) {
    if ((queue->rear + 1) % queue->size == queue->front) {
        printf("Queue is full\n");
        return;
    }
    if (queue->front == -1) queue->front = 0;
    queue->rear = (queue->rear + 1) % queue->size;
    queue->data[queue->rear] = item;
}

Node dequeue(Queue *queue) {
    Node item;
    if (queue->front == -1) {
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

int isQueueEmpty(Queue *queue) {
    return queue->front == -1;
}

int main() {
    Queue *queue = createQueue(5);
    Node node1 = {10};
    Node node2 = {20};
    Node node3 = {30};

    enqueue(queue, node1);
    enqueue(queue, node2);
    enqueue(queue, node3);

    Node node = dequeue(queue);
    printf("Dequeued: %d\n", node.value);

    node = dequeue(queue);
    printf("Dequeued: %d\n", node.value);

    enqueue(queue, node3);

    node = dequeue(queue);
    printf("Dequeued: %d\n", node.value);

    free(queue->data);
    free(queue);

    return 0;
}