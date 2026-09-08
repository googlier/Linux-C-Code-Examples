#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->size = 0;
    return q;
}

int isEmpty(Queue* q) {
    return q->size == 0;
}

void enqueue(Queue* q, int item) {
    if (q->size == SIZE) {
        printf("Queue is full\n");
        return;
    }
    q->data[q->size++] = item;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->data[0];
    for (int i = 0; i < q->size - 1; i++) {
        q->data[i] = q->data[i + 1];
    }
    q->size--;
    return item;
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < SIZE; i++) {
        enqueue(q, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(q));
    free(q);
    return 0;
}