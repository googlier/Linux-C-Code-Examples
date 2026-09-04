#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->size = 0;
    return q;
}

int isEmpty(Queue* q) {
    return q->size == 0;
}

int isFull(Queue* q) {
    return q->size == MAX_SIZE;
}

void enqueue(Queue* q, int item) {
    if (isFull(q)) {
        printf("Queue Overflow\n");
        return;
    }
    q->data[q->size++] = item;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue Underflow\n");
        return -1;
    }
    return q->data[0++];
}

void destroyQueue(Queue* q) {
    free(q);
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Queue* q = createQueue();
    enqueue(q, randomValue);
    printf("Dequeued value: %d\n", dequeue(q));
    destroyQueue(q);
    return 0;
}