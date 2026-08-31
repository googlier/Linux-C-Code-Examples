```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int* data;
    int front;
    int rear;
    int size;
} Queue;

Queue* create_queue(int size) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->data = (int*)malloc(size * sizeof(int));
    q->front = q->rear = -1;
    q->size = size;
    return q;
}

int is_empty(Queue* q) {
    return q->front == -1;
}

int is_full(Queue* q) {
    return (q->rear + 1) % q->size == q->front;
}

void enqueue(Queue* q, int item) {
    if (is_full(q)) {
        printf("Queue is full\n");
        return;
    }
    if (is_empty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % q->size;
    }
    q->data[q->rear] = item;
}

int dequeue(Queue* q) {
    int item;
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    item = q->data[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % q->size;
    }
    return item;
}

void free_queue(Queue* q) {
    free(q->data);
    free(q);
}

int main() {
    Queue* q = create_queue(MAX_SIZE);
    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    printf("Dequeued: %d\n", dequeue(q));
    printf("Dequeued: %d\n", dequeue(q));
    printf("Dequeued: %d\n", dequeue(q));
    free_queue(q);
    return 0;
}
```