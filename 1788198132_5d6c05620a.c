#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Queue;

void initQueue(Queue *q) {
    q->size = 0;
}

int isEmpty(Queue *q) {
    return q->size == 0;
}

void enqueue(Queue *q, int value) {
    if (q->size < MAX_SIZE) {
        q->data[q->size++] = value;
    }
}

int dequeue(Queue *q) {
    if (!isEmpty(q)) {
        return q->data[0];
    }
    return -1;
}

int main() {
    Queue q;
    initQueue(&q);

    srand(time(NULL));
    int operations = rand() % 10 + 5;

    for (int i = 0; i < operations; i++) {
        int choice = rand() % 2;
        if (choice == 0) {
            int value = rand() % 100;
            enqueue(&q, value);
        } else {
            printf("%d ", dequeue(&q));
        }
    }

    return 0;
}