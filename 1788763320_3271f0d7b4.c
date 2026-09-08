#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Queue;

Queue* create_queue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->size = 0;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->size == MAX) {
        printf("Queue is full!\n");
        return;
    }
    q->data[q->size++] = value;
}

int dequeue(Queue* q) {
    if (q->size == 0) {
        printf("Queue is empty!\n");
        return -1;
    }
    int value = q->data[0];
    for (int i = 1; i < q->size; i++) {
        q->data[i - 1] = q->data[i];
    }
    q->size--;
    return value;
}

int main() {
    srand(time(NULL));
    Queue* q = create_queue();
    int n = rand() % 10 + 1;
    printf("Number of elements to enqueue: %d\n", n);
    for (int i = 0; i < n; i++) {
        enqueue(q, rand() % 100);
    }
    printf("Dequeued elements:\n");
    while (q->size > 0) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    free(q);
    return 0;
}