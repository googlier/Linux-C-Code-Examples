#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
    int size;
} Queue;

void initQueue(Queue *q) {
    q->size = 0;
}

int isEmpty(Queue *q) {
    return q->size == 0;
}

int isFull(Queue *q) {
    return q->size == MAX_LEN;
}

void enqueue(Queue *q, char *item) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    strcpy(q->data + q->size * MAX_LEN, item);
    q->size++;
}

void dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    memmove(q->data, q->data + MAX_LEN, (q->size - 1) * MAX_LEN);
    q->size--;
}

int main() {
    Queue q;
    initQueue(&q);

    enqueue(&q, "Hello");
    enqueue(&q, "World");

    printf("Dequeued: %s\n", q.data);
    dequeue(&q);

    enqueue(&q, "!");
    enqueue(&q, "C");

    printf("Dequeued: %s\n", q.data);
    dequeue(&q);

    return 0;
}