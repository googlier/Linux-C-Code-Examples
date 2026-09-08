#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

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

int isEmpty(Queue* q) {
    return q->front == NULL;
}

void enqueue(Queue* q, int value) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = value;
    temp->next = NULL;

    if (isEmpty(q)) {
        q->front = q->rear = temp;
    } else {
        q->rear->next = temp;
        q->rear = temp;
    }
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }

    Node* temp = q->front;
    int popped = temp->data;

    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp);
    return popped;
}

void freeQueue(Queue* q) {
    Node* temp;
    while (!isEmpty(q)) {
        temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    free(q);
}

int main() {
    srand(time(NULL));

    Queue* q = createQueue();

    for (int i = 0; i < 10; i++) {
        int randomNum = rand() % MAX_NUM + 1;
        enqueue(q, randomNum);
        printf("Enqueued: %d\n", randomNum);
    }

    printf("\nDequeued elements:\n");
    while (!isEmpty(q)) {
        printf("Dequeued: %d\n", dequeue(q));
    }

    freeQueue(q);

    return 0;
}