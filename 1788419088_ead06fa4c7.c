#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Queue;

void initQueue(Queue *q) {
    q->size = 0;
}

int isEmpty(Queue *q) {
    return q->size == 0;
}

int isFull(Queue *q) {
    return q->size == SIZE;
}

void enqueue(Queue *q, int value) {
    if (!isFull(q)) {
        q->data[q->size++] = value;
    }
}

int dequeue(Queue *q) {
    if (!isEmpty(q)) {
        return q->data[0];
    }
    return -1;
}

void display(Queue *q) {
    for (int i = 0; i < q->size; i++) {
        printf("%d ", q->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 5; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Queue after enqueuing:\n");
    display(&q);

    printf("Dequeued element: %d\n", dequeue(&q));
    printf("Queue after dequeuing:\n");
    display(&q);

    return 0;
}