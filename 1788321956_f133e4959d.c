#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Queue;

Queue* create_queue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->size = 0;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->size < MAX_SIZE) {
        q->data[q->size++] = value;
    }
}

int dequeue(Queue* q) {
    if (q->size > 0) {
        return q->data[--q->size];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Queue* q = create_queue();
    for (int i = 0; i < 10; i++) {
        enqueue(q, rand() % 100);
    }
    printf("Dequeued values:\n");
    while (q->size > 0) {
        printf("%d\n", dequeue(q));
    }
    free(q);
    return 0;
}