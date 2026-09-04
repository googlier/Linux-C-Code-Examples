#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* elements;
    int size;
    int capacity;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->elements = (Node*)malloc(10 * sizeof(Node));
    q->size = 0;
    q->capacity = 10;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->size == q->capacity) {
        q->capacity *= 2;
        q->elements = (Node*)realloc(q->elements, q->capacity * sizeof(Node));
    }
    q->elements[q->size].value = value;
    q->size++;
}

int dequeue(Queue* q) {
    if (q->size == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = q->elements[0].value;
    for (int i = 1; i < q->size; i++) {
        q->elements[i - 1] = q->elements[i];
    }
    q->size--;
    return value;
}

void freeQueue(Queue* q) {
    free(q->elements);
    free(q);
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < 20; i++) {
        enqueue(q, rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    freeQueue(q);
    return 0;
}