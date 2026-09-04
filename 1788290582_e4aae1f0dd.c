#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int front;
    int rear;
} Queue;

void initQueue(Queue *q) {
    q->front = q->rear = -1;
}

int isFull(Queue *q) {
    return ((q->rear + 1) % ARRAY_SIZE == q->front);
}

int isEmpty(Queue *q) {
    return (q->front == -1);
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue Overflow\n");
        exit(1);
    }
    if (isEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % ARRAY_SIZE;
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
        q->front = (q->front + 1) % ARRAY_SIZE;
    }
    return value;
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);

    int numbers[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        numbers[i] = rand() % 100;
        enqueue(&q, numbers[i]);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", dequeue(&q));
    }
    printf("\n");

    return 0;
}