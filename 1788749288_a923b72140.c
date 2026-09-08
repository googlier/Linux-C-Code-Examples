#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

void init(Queue *q) {
    q->count = 0;
}

int is_empty(Queue *q) {
    return q->count == 0;
}

int is_full(Queue *q) {
    return q->count == SIZE;
}

void enqueue(Queue *q, int value) {
    if (is_full(q)) {
        printf("Queue is full\n");
        exit(1);
    }
    q->data[q->count++] = value;
}

int dequeue(Queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        exit(1);
    }
    int value = q->data[0];
    for (int i = 1; i < q->count; i++) {
        q->data[i - 1] = q->data[i];
    }
    q->count--;
    return value;
}

void display(Queue *q) {
    if (is_empty(q)) {
        printf("Queue is empty\n");
        return;
    }
    for (int i = 0; i < q->count; i++) {
        printf("%d ", q->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue q;
    init(&q);

    for (int i = 0; i < 15; i++) {
        enqueue(&q, rand() % 100);
        display(&q);
    }

    return 0;
}