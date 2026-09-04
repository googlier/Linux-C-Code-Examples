#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

typedef struct {
    int data[MAX];
    int size;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->size = 0;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->size < MAX) {
        q->data[q->size++] = value;
    }
}

int dequeue(Queue* q) {
    if (q->size > 0) {
        int value = q->data[0];
        for (int i = 1; i < q->size; i++) {
            q->data[i - 1] = q->data[i];
        }
        q->size--;
        return value;
    }
    return -1;
}

int main() {
    srand(time(0));
    Queue* q = createQueue();

    for (int i = 0; i < MAX; i++) {
        enqueue(q, rand() % 100);
    }

    while (q->size > 0) {
        printf("%d ", dequeue(q));
    }

    free(q);
    return 0;
}