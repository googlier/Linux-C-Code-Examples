#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = -1;
    q->rear = -1;
    return q;
}

int isFull(Queue* q) {
    return ((q->rear + 1) % MAX == q->front);
}

int isEmpty(Queue* q) {
    return (q->front == -1);
}

void enqueue(Queue* q, int value) {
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

int dequeue(Queue* q) {
    int item;
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    item = q->data[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX;
    }
    return item;
}

void display(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    int i = q->front;
    printf("Queue elements are:\n");
    while (i != q->rear) {
        printf("%d ", q->data[i]);
        i = (i + 1) % MAX;
    }
    printf("%d\n", q->data[i]);
}

int main() {
    Queue* q = createQueue();
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        enqueue(q, rand() % 100);
    }
    display(q);
    for (int i = 0; i < 5; i++) {
        printf("Dequeued: %d\n", dequeue(q));
    }
    display(q);
    return 0;
}