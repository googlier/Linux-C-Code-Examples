#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Queue;

Queue* create_queue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->size = 0;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->size < MAX_NUM) {
        q->data[q->size++] = value;
    }
}

int dequeue(Queue* q) {
    if (q->size > 0) {
        int value = q->data[0];
        for (int i = 0; i < q->size - 1; i++) {
            q->data[i] = q->data[i + 1];
        }
        q->size--;
        return value;
    }
    return -1;
}

void destroy_queue(Queue* q) {
    free(q);
}

int main() {
    srand(time(NULL));
    Queue* q = create_queue();
    for (int i = 0; i < 10; i++) {
        enqueue(q, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(q));
    printf("Dequeued: %d\n", dequeue(q));
    destroy_queue(q);
    return 0;
}