#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node *elements[MAX];
    int size;
} Queue;

void initQueue(Queue *q) {
    q->size = 0;
}

void enqueue(Queue *q, Node *n) {
    if (q->size >= MAX) {
        printf("Queue overflow\n");
        return;
    }
    q->elements[q->size++] = n;
}

Node *dequeue(Queue *q) {
    if (q->size == 0) {
        printf("Queue underflow\n");
        return NULL;
    }
    Node *n = q->elements[0];
    for (int i = 0; i < q->size - 1; i++) {
        q->elements[i] = q->elements[i + 1];
    }
    q->size--;
    return n;
}

int main() {
    Queue q;
    initQueue(&q);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Node *n = (Node *)malloc(sizeof(Node));
        n->data = rand() % 100;
        enqueue(&q, n);
    }

    while (q.size > 0) {
        Node *n = dequeue(&q);
        printf("%d\n", n->data);
        free(n);
    }

    return 0;
}