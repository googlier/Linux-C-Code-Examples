#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int front, rear, count;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->nodes = (Node*)malloc(SIZE * sizeof(Node));
    q->front = q->rear = q->count = 0;
    return q;
}

void enqueue(Queue* q, int data) {
    if (q->count == SIZE) {
        printf("Queue is full\n");
        return;
    }
    q->nodes[q->rear].data = data;
    q->rear = (q->rear + 1) % SIZE;
    q->count++;
}

int dequeue(Queue* q) {
    if (q->count == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int data = q->nodes[q->front].data;
    q->front = (q->front + 1) % SIZE;
    q->count--;
    return data;
}

void printQueue(Queue* q) {
    for (int i = q->front; i != q->rear; i = (i + 1) % SIZE) {
        printf("%d ", q->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < 5; i++) {
        enqueue(q, rand() % 100);
    }
    printQueue(q);
    for (int i = 0; i < 3; i++) {
        printf("Dequeued: %d\n", dequeue(q));
    }
    printQueue(q);
    free(q->nodes);
    free(q);
    return 0;
}