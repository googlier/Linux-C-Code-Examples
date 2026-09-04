#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue* q, int item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    q->rear->next = temp;
    q->rear = temp;
}

int dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty\n");
        return -1;
    }
    Node* temp = q->front;
    int item = temp->data;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return item;
}

int isFull(Queue* q, int capacity) {
    return (q->rear != NULL && q->rear->next == q->front) && (q->rear->next == q->front);
}

int isEmpty(Queue* q) {
    return q->front == NULL;
}

int main() {
    srand(time(0));
    int n = rand() % MAX + 1;
    printf("Number of elements: %d\n", n);

    Queue* q = createQueue();
    for (int i = 0; i < n; i++) {
        int item = rand() % 100;
        enqueue(q, item);
        printf("Enqueued: %d\n", item);
    }

    printf("Dequeued: %d\n", dequeue(q));
    printf("Dequeued: %d\n", dequeue(q));

    return 0;
}