#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Queue;

void enqueue(Queue *q, int value) {
    if (q->size < MAX_SIZE) {
        q->data[q->size++] = value;
    } else {
        printf("Queue is full\n");
    }
}

int dequeue(Queue *q) {
    if (q->size > 0) {
        int value = q->data[0];
        for (int i = 1; i < q->size; i++) {
            q->data[i - 1] = q->data[i];
        }
        q->size--;
        return value;
    } else {
        printf("Queue is empty\n");
        return -1;
    }
}

int main() {
    Queue q = {0};
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        enqueue(&q, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));
    return 0;
}