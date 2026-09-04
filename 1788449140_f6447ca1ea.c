#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

void initQueue(Queue *q) {
    q->count = 0;
}

int isEmpty(Queue *q) {
    return q->count == 0;
}

int isFull(Queue *q) {
    return q->count == SIZE;
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    q->data[q->count++] = value;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = q->data[0];
    for (int i = 0; i < q->count - 1; i++) {
        q->data[i] = q->data[i + 1];
    }
    q->count--;
    return value;
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < SIZE; i++) {
        enqueue(&q, rand() % 100);
    }

    while (!isEmpty(&q)) {
        printf("%d ", dequeue(&q));
    }

    return 0;
}