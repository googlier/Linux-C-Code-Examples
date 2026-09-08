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
    for (int i = 1; i < q->size; i++) {
        q->data[i - 1] = q->data[i];
    }
    q->size--;
    return value;
}

int main() {
    srand(time(0));
    Queue q;
    q.size = 0;

    int values[] = {1, 2, 3, 4, 5};
    int n = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < n; i++) {
        enqueue(&q, values[i]);
    }

    while (q.size > 0) {
        printf("%d ", dequeue(&q));
    }

    return 0;
}