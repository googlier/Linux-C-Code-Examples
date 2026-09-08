#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

void initQueue(Queue *q) {
    q->count = 0;
}

int isEmpty(Queue *q) {
    return q->count == 0;
}

void enqueue(Queue *q, int value) {
    if (q->count < SIZE) {
        q->data[q->count++] = value;
    }
}

int dequeue(Queue *q) {
    if (!isEmpty(q)) {
        int value = q->data[0];
        for (int i = 0; i < q->count - 1; i++) {
            q->data[i] = q->data[i + 1];
        }
        q->count--;
        return value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 15; i++) {
        int value = rand() % 100;
        enqueue(&q, value);
        printf("Enqueued: %d\n", value);
    }

    printf("\nDequeued elements:\n");
    while (!isEmpty(&q)) {
        int value = dequeue(&q);
        printf("Dequeued: %d\n", value);
    }

    return 0;
}