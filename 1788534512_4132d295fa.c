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

int isFull(Queue *q) {
    return (q->rear + 1) % MAX == q->front;
}

void enqueue(Queue *q, int item) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(q)) q->front = q->rear = 0;
    else q->rear = (q->rear + 1) % MAX;
    q->data[q->rear] = item;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->data[q->front];
    if (q->front == q->rear) q->front = q->rear = -1;
    else q->front = (q->front + 1) % MAX;
    return item;
}

void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    int i = q->front;
    do {
        printf("%d ", q->data[i]);
        i = (i + 1) % MAX;
    } while (i != (q->rear + 1) % MAX);
    printf("\n");
}

int main() {
    Queue q;
    initQueue(&q);

    srand(time(0));
    int n = rand() % 20 + 1;

    for (int i = 0; i < n; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Queue contents before sorting:\n");
    display(&q);

    for (int i = 0; i < n; i++) {
        enqueue(&q, dequeue(&q));
    }

    printf("Queue contents after sorting:\n");
    display(&q);

    return 0;
}