#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = -1;
    q->rear = -1;
    return q;
}

void enqueue(Queue* q, int item) {
    if ((q->rear + 1) % SIZE == q->front) {
        printf("Queue is full\n");
        return;
    }
    if (q->front == -1) q->front = 0;
    q->rear = (q->rear + 1) % SIZE;
    q->data[q->rear] = item;
}

int dequeue(Queue* q) {
    if (q->front == -1) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->data[q->front];
    if (q->front == q->rear) q->front = q->rear = -1;
    else q->front = (q->front + 1) % SIZE;
    return item;
}

void printQueue(Queue* q) {
    if (q->front == -1) {
        printf("Queue is empty\n");
        return;
    }
    for (int i = q->front; i != q->rear; i = (i + 1) % SIZE) {
        printf("%d ", q->data[i]);
    }
    printf("%d\n", q->data[q->rear]);
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < SIZE; i++) {
        enqueue(q, rand() % 100);
    }
    printf("Queue after enqueue:\n");
    printQueue(q);
    for (int i = 0; i < SIZE / 2; i++) {
        dequeue(q);
    }
    printf("Queue after dequeue:\n");
    printQueue(q);
    free(q);
    return 0;
}