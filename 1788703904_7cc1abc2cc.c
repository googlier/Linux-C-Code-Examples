#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int front, rear;
} Queue;

void initialize(Queue *q) {
    q->front = q->rear = -1;
}

int isFull(Queue *q) {
    return ((q->rear + 1) % SIZE == q->front);
}

int isEmpty(Queue *q) {
    return (q->front == -1);
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is Full\n");
    } else {
        if (isEmpty(q))
            q->front = 0;
        q->rear = (q->rear + 1) % SIZE;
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
            initialize(q);
        else
            q->front = (q->front + 1) % SIZE;
        return value;
    }
}

int main() {
    Queue q;
    initialize(&q);

    srand(time(0));
    for (int i = 0; i < 15; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Dequeued elements:\n");
    while (!isEmpty(&q)) {
        printf("%d ", dequeue(&q));
    }

    return 0;
}