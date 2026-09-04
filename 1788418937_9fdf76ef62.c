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
    q->front = q->rear = -1;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->rear == SIZE - 1)
        printf("Queue is full\n");
    else {
        if (q->front == -1)
            q->front = 0;
        q->rear++;
        q->data[q->rear] = value;
    }
}

int dequeue(Queue* q) {
    int item;
    if (q->front == -1) {
        printf("Queue is empty\n");
        return -1;
    } else {
        item = q->data[q->front];
        if (q->front == q->rear)
            q->front = q->rear = -1;
        else
            q->front++;
        return item;
    }
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < 5; i++) {
        enqueue(q, rand() % 100);
    }
    for (int i = 0; i < 5; i++) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    return 0;
}