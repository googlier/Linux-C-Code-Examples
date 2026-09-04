#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array arr;
    int front;
    int rear;
} Queue;

Queue* create_queue(int size) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->arr.data = (int*)malloc(size * sizeof(int));
    q->arr.size = size;
    q->front = q->rear = -1;
    return q;
}

int is_empty(Queue *q) {
    return q->front == -1;
}

int is_full(Queue *q) {
    return (q->rear + 1) % q->arr.size == q->front;
}

void enqueue(Queue *q, int value) {
    if (is_full(q)) {
        printf("Queue is full!\n");
        return;
    }
    if (is_empty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % q->arr.size;
    }
    q->arr.data[q->rear] = value;
}

int dequeue(Queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    int value = q->arr.data[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % q->arr.size;
    }
    return value;
}

void display(Queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty!\n");
        return;
    }
    int i = q->front;
    printf("Queue: ");
    while (i != q->rear) {
        printf("%d ", q->arr.data[i]);
        i = (i + 1) % q->arr.size;
    }
    printf("%d\n", q->arr.data[q->rear]);
}

int main() {
    int size = 5;
    Queue *q = create_queue(size);
    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    enqueue(q, 40);
    enqueue(q, 50);
    display(q);
    dequeue(q);
    dequeue(q);
    display(q);
    free(q->arr.data);
    free(q);
    return 0;
}