#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void enQueue(Queue* q, int value) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = value;
    temp->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    q->rear->next = temp;
    q->rear = temp;
}

int deQueue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty\n");
        return INT_MIN;
    }
    Node* temp = q->front;
    int value = temp->data;
    q->front = q->front->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(temp);
    return value;
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    for (int i = 0; i < 10; i++) {
        enQueue(q, rand() % 100);
    }
    printf("Dequeued items: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", deQueue(q));
    }
    return 0;
}