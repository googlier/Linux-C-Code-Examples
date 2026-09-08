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

int is_empty(Queue* q) {
    return q->size == 0;
}

void enqueue(Queue* q, int value) {
    if (q->size >= MAX_SIZE) {
        printf("Queue overflow\n");
        return;
    }
    q->data[q->size++] = value;
}

int dequeue(Queue* q) {
    if (is_empty(q)) {
        printf("Queue underflow\n");
        return -1;
    }
    return q->data[0], memmove(q->data, q->data + 1, --q->size * sizeof(int));
}

int main() {
    srand(time(NULL));
    Queue* q = create_queue();
    for (int i = 0; i < 10; i++) {
        enqueue(q, rand() % 100);
    }
    while (!is_empty(q)) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    free(q);
    return 0;
}