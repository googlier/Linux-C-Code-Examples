#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node *array[MAX];
    int front, rear, size;
} Queue;

Queue* createQueue(int capacity) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->front = q->size = 0;
    q->rear = capacity - 1;
    return q;
}

int isFull(Queue *q) {
    return (q->size == MAX);
}

int isEmpty(Queue *q) {
    return (q->size == 0);
}

void enqueue(Queue *q, Node *item) {
    if (isFull(q)) return;
    q->rear = (q->rear + 1) % MAX;
    q->array[q->rear] = item;
    q->size = q->size + 1;
}

Node* dequeue(Queue *q) {
    if (isEmpty(q)) return NULL;
    Node *item = q->array[q->front];
    q->front = (q->front + 1) % MAX;
    q->size = q->size - 1;
    return item;
}

Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    return newNode;
}

void displayQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    for (int i = q->front; i < q->front + q->size; i++) {
        printf("%d ", q->array[i % MAX]->data);
    }
    printf("\n");
}

int main() {
    Queue *q = createQueue(MAX);
    enqueue(q, createNode(10));
    enqueue(q, createNode(20));
    enqueue(q, createNode(30));
    displayQueue(q);
    Node *dequeued = dequeue(q);
    if (dequeued) printf("Dequeued: %d\n", dequeued->data);
    displayQueue(q);
    return 0;
}