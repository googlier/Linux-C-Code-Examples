```c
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
    return ((q->rear + 1) % SIZE == q->front);
}

int isEmpty(Queue *q) {
    return (q->front == -1);
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is Full\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % SIZE;
    q->data[q->rear] = value;
}

int dequeue(Queue *q) {
    int value;
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
        return -1;
    }
    value = q->data[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % SIZE;
    }
    return value;
}

int main() {
    Queue q;
    initQueue(&q);

    srand(time(0));
    for (int i = 0; i < 15; i++) {
        int value = rand() % 100;
        enqueue(&q, value);
        printf("Enqueued: %d\n", value);
    }

    for (int i = 0; i < 15; i++) {
        int value = dequeue(&q);
        if (value != -1) {
            printf("Dequeued: %d\n", value);
        }
    }

    return 0;
}
```