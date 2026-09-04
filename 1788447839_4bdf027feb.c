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
    if (isFull(q)) {
        printf("Queue Overflow\n");
    } else {
        q->data[q->size++] = value;
    }
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    } else {
        return q->data[0], memmove(q->data, q->data + 1, sizeof(int) * --q->size);
    }
}

void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is Empty\n");
    } else {
        for (int i = 0; i < q->size; i++) {
            printf("%d ", q->data[i]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < SIZE; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Original Queue: ");
    display(&q);

    for (int i = 0; i < SIZE / 2; i++) {
        dequeue(&q);
    }

    printf("Queue after Dequeue operations: ");
    display(&q);

    return 0;
}