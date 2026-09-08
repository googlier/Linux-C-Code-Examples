#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Queue;

Queue* create_queue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->count = 0;
    return q;
}

void enqueue(Queue* q, int value) {
    if (q->count < ARRAY_SIZE) {
        q->data[q->count] = value;
        q->count++;
    }
}

int dequeue(Queue* q) {
    if (q->count > 0) {
        int value = q->data[0];
        for (int i = 0; i < q->count - 1; i++) {
            q->data[i] = q->data[i + 1];
        }
        q->count--;
        return value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Queue* queue = create_queue();

    for (int i = 0; i < 15; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", dequeue(queue));
    }

    free(queue);
    return 0;
}