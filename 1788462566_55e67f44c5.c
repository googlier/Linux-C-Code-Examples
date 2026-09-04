#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Queue;

void enqueue(Queue *q, int value) {
    if (q->size == MAX) {
        printf("Queue is full\n");
        return;
    }
    q->data[q->size++] = value;
}

int dequeue(Queue *q) {
    if (q->size == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = q->data[0];
    for (int i = 0; i < q->size - 1; i++) {
        q->data[i] = q->data[i + 1];
    }
    q->size--;
    return value;
}

int main() {
    srand(time(0));
    Queue q = {0};
    for (int i = 0; i < 10; i++) {
        enqueue(&q, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));
    return 0;
}