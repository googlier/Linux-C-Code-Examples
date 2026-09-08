#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* elements;
    int size;
    int capacity;
} Queue;

Queue* createQueue(int capacity) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->elements = (Node*)malloc(capacity * sizeof(Node));
    q->size = 0;
    q->capacity = capacity;
    return q;
}

void enqueue(Queue* q, int data) {
    if (q->size == q->capacity) {
        q->capacity *= 2;
        q->elements = (Node*)realloc(q->elements, q->capacity * sizeof(Node));
    }
    q->elements[q->size].data = data;
    q->size++;
}

int dequeue(Queue* q) {
    if (q->size == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int data = q->elements[0].data;
    for (int i = 1; i < q->size; i++) {
        q->elements[i - 1] = q->elements[i];
    }
    q->size--;
    return data;
}

int isEmpty(Queue* q) {
    return q->size == 0;
}

void destroyQueue(Queue* q) {
    free(q->elements);
    free(q);
}

int main() {
    srand(time(NULL));
    Queue* q = createQueue(2);

    for (int i = 0; i < 5; i++) {
        enqueue(q, rand() % 100);
    }

    while (!isEmpty(q)) {
        printf("%d\n", dequeue(q));
    }

    destroyQueue(q);
    return 0;
}