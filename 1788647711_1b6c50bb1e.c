#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int* elements;
} Array;

typedef struct {
    int* head;
    int* tail;
    int capacity;
    int count;
} Queue;

Queue* createQueue(int capacity) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->head = (int*)malloc(capacity * sizeof(int));
    q->tail = q->head;
    q->capacity = capacity;
    q->count = 0;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->count == q->capacity) {
        q->capacity *= 2;
        q->head = (int*)realloc(q->head, q->capacity * sizeof(int));
        q->tail = q->head + q->count;
    }
    *q->tail++ = value;
    q->count++;
}

int dequeue(Queue* q) {
    if (q->count == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int value = *q->head++;
    q->count--;
    return value;
}

void shuffleArray(Array* arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->elements[i];
        arr->elements[i] = arr->elements[j];
        arr->elements[j] = temp;
    }
}

int main() {
    Array arr = {5, (int[]){1, 2, 3, 4, 5}};
    shuffleArray(&arr);

    Queue* q = createQueue(5);
    for (int i = 0; i < arr.size; i++) {
        enqueue(q, arr.elements[i]);
    }

    while (q->count > 0) {
        printf("%d ", dequeue(q));
    }

    free(q->head);
    free(q);

    return 0;
}