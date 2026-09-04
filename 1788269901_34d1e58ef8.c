#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = -1;
    return q;
}

int isEmpty(Queue* q) {
    return q->front == -1;
}

int isFull(Queue* q) {
    return (q->rear + 1) % MAX_SIZE == q->front;
}

void enqueue(Queue* q, int item) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % MAX_SIZE;
    }
    q->data[q->rear] = item;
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
        q->front = (q->front + 1) % MAX_SIZE;
    }
    return item;
}

void destroyQueue(Queue* q) {
    free(q);
}

int main() {
    srand(time(NULL));
    Queue* q = createQueue();
    int n = rand() % 20 + 10; // Random number between 10 and 29
    for (int i = 0; i < n; i++) {
        enqueue(q, rand() % 100); // Random number between 0 and 99
    }
    printf("Dequeued elements: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    destroyQueue(q);
    return 0;
}