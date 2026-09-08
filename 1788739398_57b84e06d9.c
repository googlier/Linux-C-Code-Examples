#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int value;
} Data;

typedef struct {
    Data data[MAX];
    int size;
} Queue;

void enqueue(Queue *q, Data item) {
    if (q->size < MAX) {
        q->data[q->size++] = item;
    } else {
        printf("Queue is full\n");
    }
}

Data dequeue(Queue *q) {
    Data item;
    if (q->size > 0) {
        item = q->data[0];
        for (int i = 1; i < q->size; i++) {
            q->data[i-1] = q->data[i];
        }
        q->size--;
        return item;
    } else {
        printf("Queue is empty\n");
        item.value = -1;
        return item;
    }
}

int main() {
    Queue q;
    q.size = 0;

    enqueue(&q, (Data){5});
    enqueue(&q, (Data){10});
    enqueue(&q, (Data){15});

    printf("Dequeued: %d\n", dequeue(&q).value);
    printf("Dequeued: %d\n", dequeue(&q).value);
    printf("Dequeued: %d\n", dequeue(&q).value);

    return 0;
}