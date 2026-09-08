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
        printf("Queue is Full\n");
    } else {
        if (q->front == -1)
            q->front = 0;
        q->rear = (q->rear + 1) % MAX;
        q->data[q->rear] = value;
    }
}

int dequeue(Queue *q) {
    int value;
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return -1;
    } else {
        value = q->data[q->front];
        if (q->front == q->rear)
            q->front = q->rear = -1;
        else
            q->front = (q->front + 1) % MAX;
        return value;
    }
}

int main() {
    Queue q;
    initQueue(&q);

    srand(time(0));
    for (int i = 0; i < 15; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < 15; i++) {
        printf("%d ", dequeue(&q));
    }

    return 0;
}