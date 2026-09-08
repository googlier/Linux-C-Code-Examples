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
    int count;
} Queue;

Queue* createQueue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->elements = (Node*)malloc(SIZE * sizeof(Node));
    q->front = q->rear = q->count = 0;
    return q;
}

void enqueue(Queue *q, int data) {
    if (q->count == SIZE) {
        printf("Queue is full!\n");
        return;
    }
    q->elements[q->rear] = (Node){data};
    q->rear = (q->rear + 1) % SIZE;
    q->count++;
}

int dequeue(Queue *q) {
    if (q->count == 0) {
        printf("Queue is empty!\n");
        return -1;
    }
    int data = q->elements[q->front].data;
    q->front = (q->front + 1) % SIZE;
    q->count--;
    return data;
}

void display(Queue *q) {
    if (q->count == 0) {
        printf("Queue is empty!\n");
        return;
    }
    printf("Queue: ");
    for (int i = q->front; i != q->rear; i = (i + 1) % SIZE) {
        printf("%d ", q->elements[i].data);
    }
    printf("%d\n", q->elements[q->rear].data);
}

int main() {
    srand(time(NULL));
    Queue *queue = createQueue();

    for (int i = 0; i < 5; i++) {
        enqueue(queue, rand() % 100);
    }

    display(queue);

    for (int i = 0; i < 3; i++) {
        int removed = dequeue(queue);
        printf("Removed: %d\n", removed);
    }

    display(queue);

    free(queue->elements);
    free(queue);

    return 0;
}