#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_QUEUE_SIZE 100

typedef struct {
    int data[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

Queue* getQueueInstance() {
    static Queue* instance = NULL;
    if (instance == NULL) {
        instance = (Queue*)malloc(sizeof(Queue));
        instance->front = -1;
        instance->rear = -1;
    }
    return instance;
}

int isQueueEmpty(Queue* q) {
    return (q->front == -1);
}

int isQueueFull(Queue* q) {
    return ((q->rear + 1) % MAX_QUEUE_SIZE == q->front);
}

void enqueue(Queue* q, int value) {
    if (isQueueFull(q)) {
        printf("Queue is Full\n");
        return;
    }
    if (isQueueEmpty(q)) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->data[q->rear] = value;
}

int dequeue(Queue* q) {
    int value;
    if (isQueueEmpty(q)) {
        printf("Queue is Empty\n");
        return -1;
    }
    value = q->data[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    }
    return value;
}

int main() {
    srand(time(NULL));
    Queue* queue = getQueueInstance();
    
    for (int i = 0; i < 15; i++) {
        enqueue(queue, rand() % 100);
    }
    
    for (int i = 0; i < 15; i++) {
        printf("%d ", dequeue(queue));
    }
    
    return 0;
}