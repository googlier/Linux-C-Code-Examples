#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int size;
} Queue;

Queue* create_queue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->size = 0;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->size < SIZE) {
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

void print_queue(Queue* q) {
    for (int i = 0; i < q->size; i++) {
        printf("%d ", q->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Queue* q = create_queue();
    for (int i = 0; i < 10; i++) {
        enqueue(q, rand() % 100);
    }
    print_queue(q);
    for (int i = 0; i < 5; i++) {
        printf("Dequeued: %d\n", dequeue(q));
    }
    print_queue(q);
    free(q);
    return 0;
}