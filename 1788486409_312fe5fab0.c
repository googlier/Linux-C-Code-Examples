#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[MAX_NUM];
    int count;
} Queue;

void initQueue(Queue *q) {
    q->count = 0;
}

int isEmpty(Queue *q) {
    return q->count == 0;
}

int isFull(Queue *q) {
    return q->count == MAX_NUM;
}

void enqueue(Queue *q, Item item) {
    if (!isFull(q)) {
        q->items[q->count++] = item;
    }
}

Item dequeue(Queue *q) {
    if (!isEmpty(q)) {
        Item item = q->items[0];
        for (int i = 0; i < q->count - 1; i++) {
            q->items[i] = q->items[i + 1];
        }
        q->count--;
        return item;
    }
    Item emptyItem = {0};
    return emptyItem;
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % MAX_NUM};
        enqueue(&q, item);
    }

    while (!isEmpty(&q)) {
        Item item = dequeue(&q);
        printf("Dequeued: %d\n", item.value);
    }

    return 0;
}