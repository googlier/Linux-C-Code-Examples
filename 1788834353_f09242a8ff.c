#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node *elements;
    int front;
    int rear;
    int size;
} Queue;

Queue* createQueue(int size) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->elements = (Node*)malloc(size * sizeof(Node));
    q->front = -1;
    q->rear = -1;
    q->size = size;
    return q;
}

int isEmpty(Queue *q) {
    return q->front == -1;
}

int isFull(Queue *q) {
    return (q->rear + 1) % q->size == q->front;
}

void enqueue(Queue *q, int data) {
    if (isFull(q)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % q->size;
    q->elements[q->rear].data = data;
}

int dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int data = q->elements[q->front].data;
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % q->size;
    }
    return data;
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Queue *q = createQueue(SIZE);
    for (int i = 0; i < SIZE; i++) {
        enqueue(q, arr[i]);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", dequeue(q));
    }
    printf("\n");

    free(q->elements);
    free(q);

    return 0;
}