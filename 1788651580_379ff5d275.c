#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = q->rear = -1;
}

int isEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, int value) {
    if (q->rear == MAX - 1) {
        printf("Queue Overflow\n");
        return;
    }
    if (isEmpty(q))
        q->front = 0;
    q->rear++;
    q->data[q->rear] = value;
}

int dequeue(Queue *q) {
    int value;
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }
    value = q->data[q->front];
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front++;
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
    for (int i = 0; i < 10; i++) {
        printf("%d ", dequeue(&q));
    }
    printf("\n");
    return 0;
}