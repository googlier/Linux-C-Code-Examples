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

int isEmpty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, int value) {
    if ((q->rear + 1) % SIZE == q->front) {
        printf("Queue is full\n");
    } else if (isEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % SIZE;
    }
    q->data[q->rear] = value;
}

int dequeue(Queue* q) {
    int value;
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    } else if (q->front == q->rear) {
        value = q->data[q->front];
        q->front = q->rear = -1;
    } else {
        value = q->data[q->front];
        q->front = (q->front + 1) % SIZE;
    }
    return value;
}

void display(Queue* q) {
    int i;
    if (isEmpty(q)) {
        printf("Queue is empty\n");
    } else {
        for (i = q->front; i != q->rear; i = (i + 1) % SIZE) {
            printf("%d ", q->data[i]);
        }
        printf("%d ", q->data[i]);
    }
}

int main() {
    srand(time(NULL));
    Queue* q = createQueue();
    int i;

    for (i = 0; i < SIZE; i++) {
        enqueue(q, rand() % 100);
    }

    printf("Queue elements:\n");
    display(q);

    for (i = 0; i < SIZE / 2; i++) {
        dequeue(q);
    }

    printf("\nAfter dequeuing %d elements:\n", SIZE / 2);
    display(q);

    return 0;
}