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

int isFull(Queue *q) {
    return ((q->rear + 1) % MAX == q->front);
}

int isEmpty(Queue *q) {
    return (q->front == -1);
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % MAX;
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
        q->front = (q->front + 1) % MAX;
    }
    return value;
}

void printQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    int i;
    if (q->front <= q->rear) {
        for (i = q->front; i <= q->rear; i++) {
            printf("%d ", q->data[i]);
        }
    } else {
        for (i = q->front; i < MAX; i++) {
            printf("%d ", q->data[i]);
        }
        for (i = 0; i <= q->rear; i++) {
            printf("%d ", q->data[i]);
        }
    }
    printf("\n");
}

int main() {
    Queue q;
    initQueue(&q);

    srand(time(0));
    int n = rand() % 10 + 5;

    printf("Enqueueing %d elements\n", n);
    for (int i = 0; i < n; i++) {
        enqueue(&q, rand() % 100);
    }
    printQueue(&q);

    printf("Dequeueing 3 elements\n");
    for (int i = 0; i < 3; i++) {
        printf("Dequeued: %d\n", dequeue(&q));
    }
    printQueue(&q);

    return 0;
}