#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Queue;

void enqueue(Queue *q, int value) {
    if (q->size == MAX_SIZE) {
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
    Queue q;
    q.size = 0;

    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Dequeued elements:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d\n", dequeue(&q));
    }

    return 0;
}