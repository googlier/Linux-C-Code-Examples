#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Queue;

void initQueue(Queue *q) {
    for (int i = 0; i < SIZE; i++) {
        q->data[i] = 0;
    }
}

int isEmpty(Queue *q) {
    return q->data[0] == 0;
}

int isFull(Queue *q) {
    return q->data[SIZE - 1] != 0;
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    for (int i = SIZE - 1; i > 0; i--) {
        q->data[i] = q->data[i - 1];
    }
    q->data[0] = value;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = q->data[SIZE - 1];
    for (int i = 0; i < SIZE - 1; i++) {
        q->data[i] = q->data[i + 1];
    }
    q->data[SIZE - 1] = 0;
    return value;
}

int main() {
    Queue q;
    initQueue(&q);

    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", dequeue(&q));
    }
    printf("\n");

    return 0;
}