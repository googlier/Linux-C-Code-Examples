#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->count = 0;
    return q;
}

int isFull(Queue* q) {
    return q->count == SIZE;
}

int isEmpty(Queue* q) {
    return q->count == 0;
}

void enqueue(Queue* q, int value) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    q->data[q->count++] = value;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = q->data[0];
    for (int i = 1; i < q->count; i++) {
        q->data[i - 1] = q->data[i];
    }
    q->count--;
    return value;
}

int main() {
    srand(time(0));
    Queue* q = createQueue();

    for (int i = 0; i < SIZE; i++) {
        enqueue(q, rand() % 100);
    }

    while (!isEmpty(q)) {
        printf("%d ", dequeue(q));
    }

    free(q);
    return 0;
}