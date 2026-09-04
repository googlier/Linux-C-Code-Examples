#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node nodes[SIZE];
    int count;
} Queue;

void initQueue(Queue *q) {
    q->count = 0;
}

int isFull(Queue *q) {
    return q->count == SIZE;
}

int isEmpty(Queue *q) {
    return q->count == 0;
}

void enqueue(Queue *q, Node item) {
    if (isFull(q)) {
        printf("Queue is full\n");
        exit(1);
    }
    q->nodes[q->count++] = item;
}

Node dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        exit(1);
    }
    Node item = q->nodes[0];
    for (int i = 1; i < q->count; i++) {
        q->nodes[i - 1] = q->nodes[i];
    }
    q->count--;
    return item;
}

int main() {
    srand(time(0));

    Queue q;
    initQueue(&q);

    for (int i = 0; i < 5; i++) {
        Node node;
        node.value = rand() % 100;
        enqueue(&q, node);
    }

    while (!isEmpty(&q)) {
        Node node = dequeue(&q);
        printf("Dequeued: %d\n", node.value);
    }

    return 0;
}