#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int data[MAX_LEN];
    int size;
} Queue;

void enqueue(Queue *q, int item) {
    if (q->size >= MAX_LEN) {
        printf("Queue overflow\n");
        return;
    }
    q->data[q->size++] = item;
}

int dequeue(Queue *q) {
    if (q->size <= 0) {
        printf("Queue underflow\n");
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
    Queue q;
    q.size = 0;

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        enqueue(&q, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (q.size > 0) {
        printf("%d ", dequeue(&q));
    }
    printf("\n");

    return 0;
}