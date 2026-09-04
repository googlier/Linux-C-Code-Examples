#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int front, rear;
} Queue;

Queue* createQueue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->nodes = (Node*)malloc(ARRAY_SIZE * sizeof(Node));
    q->front = q->rear = -1;
    return q;
}

void enqueue(Queue *q, Node item) {
    if ((q->rear + 1) % ARRAY_SIZE == q->front) {
        printf("Queue is full\n");
        return;
    }
    if (q->front == -1) q->front = q->rear = 0;
    else q->rear = (q->rear + 1) % ARRAY_SIZE;
    q->nodes[q->rear] = item;
}

Node dequeue(Queue *q) {
    Node item;
    if (q->front == -1) {
        printf("Queue is empty\n");
        item.data = -1;
    } else {
        item = q->nodes[q->front];
        if (q->front == q->rear) q->front = q->rear = -1;
        else q->front = (q->front + 1) % ARRAY_SIZE;
    }
    return item;
}

int isFull(Queue *q) {
    return ((q->rear + 1) % ARRAY_SIZE == q->front);
}

int isEmpty(Queue *q) {
    return (q->front == -1);
}

void display(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return;
    }
    int i;
    printf("Queue elements: ");
    for (i = q->front; i != q->rear; i = (i + 1) % ARRAY_SIZE) {
        printf("%d ", q->nodes[i].data);
    }
    printf("%d\n", q->nodes[i].data);
}

int main() {
    srand(time(0));
    Queue *q = createQueue();
    Node item;

    for (int i = 0; i < 15; i++) {
        item.data = rand() % 100;
        enqueue(q, item);
    }

    display(q);

    while (!isEmpty(q)) {
        item = dequeue(q);
        printf("Dequeued: %d\n", item.data);
    }

    free(q->nodes);
    free(q);

    return 0;
}