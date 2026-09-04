#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* front;
    Node* rear;
} Queue;

void enqueue(Queue* q, int item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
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

int is_empty(Queue* q) {
    return q->front == NULL;
}

int main() {
    srand(time(0));
    Queue q;
    q.front = q.rear = NULL;

    enqueue(&q, rand() % 100);
    enqueue(&q, rand() % 100);
    enqueue(&q, rand() % 100);

    while (!is_empty(&q)) {
        printf("%d ", dequeue(&q));
    }

    return 0;
}