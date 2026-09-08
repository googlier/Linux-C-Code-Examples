#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->size = 0;
    return q;
}

int isFull(Queue* q) {
    return q->size == ARRAY_SIZE;
}

int isEmpty(Queue* q) {
    return q->size == 0;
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
    int item = q->data[0];
    for (int i = 0; i < q->size - 1; i++) {
        q->data[i] = q->data[i + 1];
    }
    q->size--;
    return item;
}

void display(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue elements: ");
    for (int i = 0; i < q->size; i++) {
        printf("%d ", q->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < 15; i++) {
        enqueue(q, rand() % 100);
    }
    display(q);
    for (int i = 0; i < 5; i++) {
        dequeue(q);
    }
    display(q);
    free(q);
    return 0;
}