#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Queue;

void enqueue(Queue *q, int item) {
    if (q->size == MAX) {
        printf("Queue is full\n");
        return;
    }
    q->data[q->size++] = item;
}

int dequeue(Queue *q) {
    if (q->size == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->data[0];
    for (int i = 0; i < q->size - 1; i++) {
        q->data[i] = q->data[i + 1];
    }
    q->size--;
    return item;
}

void display(Queue *q) {
    if (q->size == 0) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue: ");
    for (int i = 0; i < q->size; i++) {
        printf("%d ", q->data[i]);
    }
    printf("\n");
}

int main() {
    Queue q;
    q.size = 0;

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        enqueue(&q, rand() % 100);
    }

    display(&q);

    for (int i = 0; i < 5; i++) {
        dequeue(&q);
    }

    display(&q);

    return 0;
}