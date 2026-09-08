#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int front, rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = -1;
    return q;
}

void enqueue(Queue* q, int item) {
    if (q->rear == ARRAY_SIZE - 1) {
        printf("Queue is full\n");
        return;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->rear++;
    q->data[q->rear] = item;
}

int dequeue(Queue* q) {
    if (q->front == -1) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->data[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front++;
    }
    return item;
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        enqueue(q, rand() % 100);
    }
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    free(q);
    return 0;
}