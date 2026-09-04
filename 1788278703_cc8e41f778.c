#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int front;
    int rear;
    int count;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = q->count = 0;
    return q;
}

int isFull(Queue* q) {
    return q->count == SIZE;
}

int isEmpty(Queue* q) {
    return q->count == 0;
}

void enqueue(Queue* q, int item) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    q->data[q->rear++] = item;
    q->count++;
    if (q->rear == SIZE)
        q->rear = 0;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->data[q->front++];
    q->count--;
    if (q->front == SIZE)
        q->front = 0;
    return item;
}

void display(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    int i = q->front;
    do {
        printf("%d ", q->data[i]);
        i = (i + 1) % SIZE;
    } while (i != q->rear);
    printf("\n");
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < SIZE; i++) {
        enqueue(q, rand() % 100);
    }
    display(q);
    for (int i = 0; i < SIZE / 2; i++) {
        dequeue(q);
    }
    display(q);
    return 0;
}