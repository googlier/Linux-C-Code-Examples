#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node* nodes;
    int size;
} Queue;

Queue* createQueue(int size) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->nodes = (Node*)malloc(size * sizeof(Node));
    q->size = size;
    return q;
}

void enqueue(Queue* q, int value) {
    static int front = -1, rear = -1;
    if ((front == 0 && rear == q->size - 1) || (front == rear + 1)) {
        printf("Queue is full\n");
    } else {
        if (front == -1) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % q->size;
        }
        q->nodes[rear].data = value;
    }
}

int dequeue(Queue* q) {
    static int front = -1, rear = -1;
    if (front == -1) {
        printf("Queue is empty\n");
        return -1;
    } else {
        int value = q->nodes[front].data;
        if (front == rear) {
            front = rear = -1;
        } else {
            front = (front + 1) % q->size;
        }
        return value;
    }
}

int main() {
    srand(time(0));
    Queue* q = createQueue(ARRAY_SIZE);
    int i;

    for (i = 0; i < ARRAY_SIZE; i++) {
        enqueue(q, rand() % 100);
    }

    printf("Dequeued elements: ");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", dequeue(q));
    }

    free(q->nodes);
    free(q);
    return 0;
}