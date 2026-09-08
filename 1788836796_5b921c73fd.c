#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element elements[SIZE];
    int count;
} Queue;

void initQueue(Queue *q) {
    q->count = 0;
}

int isEmpty(Queue *q) {
    return q->count == 0;
}

int isFull(Queue *q) {
    return q->count == SIZE;
}

void enqueue(Queue *q, int value) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    q->elements[q->count].value = value;
    q->count++;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = q->elements[0].value;
    for (int i = 0; i < q->count - 1; i++) {
        q->elements[i] = q->elements[i + 1];
    }
    q->count--;
    return value;
}

void printQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue elements: ");
    for (int i = 0; i < q->count; i++) {
        printf("%d ", q->elements[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 15; i++) {
        enqueue(&q, rand() % 100);
    }

    printQueue(&q);

    for (int i = 0; i < 10; i++) {
        dequeue(&q);
    }

    printQueue(&q);

    return 0;
}