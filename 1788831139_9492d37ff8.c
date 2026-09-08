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
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->data = (Node*)malloc(size * sizeof(Node));
    q->front = q->rear = -1;
    q->size = size;
    return q;
}

int isFull(Queue *q) {
    return ((q->rear + 1) % q->size == q->front);
}

int isEmpty(Queue *q) {
    return (q->front == -1);
}

void enqueue(Queue *q, Node item) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % q->size;
    }
    q->data[q->rear] = item;
}

Node dequeue(Queue *q) {
    Node item;
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        item.value = -1;
        return item;
    }
    item = q->data[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % q->size;
    }
    return item;
}

int main() {
    Queue *q = createQueue(5);
    Node item1 = {10};
    Node item2 = {20};
    enqueue(q, item1);
    enqueue(q, item2);
    Node item3 = dequeue(q);
    printf("Dequeued item: %d\n", item3.value);
    free(q->data);
    free(q);
    return 0;
}