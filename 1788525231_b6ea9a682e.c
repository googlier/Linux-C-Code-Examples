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

int isFull(Queue *q) {
    return (q->rear + 1) % SIZE == q->front;
}

int isEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % SIZE;
    }
    q->data[q->rear] = value;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = q->data[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % SIZE;
    }
    return value;
}

void printQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    int i = q->front;
    do {
        printf("%d ", q->data[i]);
        i = (i + 1) % SIZE;
    } while (i != (q->rear + 1) % SIZE);
    printf("\n");
}

int main() {
    srand(time(NULL));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 5; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Initial Queue: ");
    printQueue(&q);

    for (int i = 0; i < 3; i++) {
        dequeue(&q);
    }

    printf("Queue after dequeue: ");
    printQueue(&q);

    return 0;
}