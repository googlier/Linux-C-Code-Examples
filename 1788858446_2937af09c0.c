#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->count = 0;
    return q;
}

int isEmpty(Queue* q) {
    return q->count == 0;
}

void enqueue(Queue* q, int item) {
    if (q->count < SIZE) {
        q->data[q->count++] = item;
    } else {
        printf("Queue overflow\n");
    }
}

int dequeue(Queue* q) {
    if (!isEmpty(q)) {
        int item = q->data[0];
        for (int i = 0; i < q->count - 1; i++) {
            q->data[i] = q->data[i + 1];
        }
        q->count--;
        return item;
    } else {
        printf("Queue underflow\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    Queue* q = createQueue();

    for (int i = 0; i < 5; i++) {
        enqueue(q, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (!isEmpty(q)) {
        printf("%d ", dequeue(q));
    }
    printf("\n");

    free(q);
    return 0;
}