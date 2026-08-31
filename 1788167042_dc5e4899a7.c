#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node *elements;
    int front;
    int rear;
    int size;
} Queue;

void initQueue(Queue *q) {
    q->elements = (Node *)malloc(MAX * sizeof(Node));
    q->front = -1;
    q->rear = -1;
    q->size = 0;
}

int isEmpty(Queue *q) {
    return q->size == 0;
}

int isFull(Queue *q) {
    return q->size == MAX;
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue Overflow\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % MAX;
    q->elements[q->rear].data = value;
    q->size++;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }
    int value = q->elements[q->front].data;
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX;
    }
    q->size--;
    return value;
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 10; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (!isEmpty(&q)) {
        printf("%d ", dequeue(&q));
    }

    free(q.elements);
    return 0;
}