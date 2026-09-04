#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Node;

typedef struct {
    Node* elements;
    int front;
    int rear;
    int size;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->elements = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    q->front = -1;
    q->rear = -1;
    q->size = 0;
    return q;
}

void enqueue(Queue* q, Node item) {
    if (q->size == ARRAY_SIZE) {
        printf("Queue is full\n");
        return;
    }
    if (q->front == -1) q->front = 0;
    q->rear = (q->rear + 1) % ARRAY_SIZE;
    q->elements[q->rear] = item;
    q->size++;
}

Node dequeue(Queue* q) {
    if (q->size == 0) {
        printf("Queue is empty\n");
        Node emptyNode = {0};
        return emptyNode;
    }
    Node item = q->elements[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % ARRAY_SIZE;
    }
    q->size--;
    return item;
}

int main() {
    srand(time(NULL));
    Queue* q = createQueue();
    Node item;
    item.value = rand() % 100;
    enqueue(q, item);
    item = dequeue(q);
    printf("Dequeued value: %d\n", item.value);
    free(q->elements);
    free(q);
    return 0;
}