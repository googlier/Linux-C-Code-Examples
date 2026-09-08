#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int front;
    int rear;
} Queue;

void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isEmpty(Queue *q) {
    return (q->front == -1 && q->rear == -1);
}

int isFull(Queue *q) {
    return (q->rear == SIZE - 1);
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue Overflow\n");
        exit(1);
    }
    if (isEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear++;
    }
    q->data[q->rear] = value;
}

int dequeue(Queue *q) {
    int value;
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        exit(1);
    }
    value = q->data[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front++;
    }
    return value;
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < SIZE; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (!isEmpty(&q)) {
        printf("%d ", dequeue(&q));
    }

    return 0;
}