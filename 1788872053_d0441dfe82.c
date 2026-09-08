#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int front, rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = -1;
    return q;
}

int isFull(Queue* q) {
    return (q->rear == SIZE - 1);
}

int isEmpty(Queue* q) {
    return (q->front == -1);
}

void enqueue(Queue* q, int item) {
    if (isFull(q)) {
        printf("Queue is full\n");
    } else {
        if (q->front == -1) q->front = 0;
        q->rear++;
        q->data[q->rear] = item;
    }
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    } else {
        int item = q->data[q->front];
        if (q->front == q->rear) q->front = q->rear = -1;
        else q->front++;
        return item;
    }
}

int main() {
    Queue* q = createQueue();
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        enqueue(q, rand() % 100);
    }
    while (!isEmpty(q)) {
        printf("%d ", dequeue(q));
    }
    return 0;
}