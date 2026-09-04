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

void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue elements: ");
    int i = q->front;
    while (i != q->rear) {
        printf("%d ", q->data[i]);
        i = (i + 1) % MAX;
    }
    printf("%d\n", q->data[i]);
}

int main() {
    Queue q;
    initQueue(&q);

    srand(time(0));
    int n = rand() % 10 + 1;

    for (int i = 0; i < n; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Initial queue:\n");
    display(&q);

    int x = rand() % n;
    printf("Removing %d elements from the queue\n", x);
    for (int i = 0; i < x; i++) {
        dequeue(&q);
    }

    printf("Queue after removing elements:\n");
    display(&q);

    return 0;
}