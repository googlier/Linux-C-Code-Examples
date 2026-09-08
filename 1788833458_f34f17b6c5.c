#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

void enqueue(Queue* q, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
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
    int data = temp->data;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return data;
}

int isFull(Queue* q, int capacity) {
    Node* temp = (Node*)malloc(sizeof(Node));
    if (temp == NULL) {
        return 1;
    }
    free(temp);
    return 0;
}

int main() {
    srand(time(0));
    int capacity = 5 + rand() % 6;
    Queue* q = createQueue();

    for (int i = 0; i < capacity; i++) {
        enqueue(q, rand() % 100);
    }

    printf("Dequeued elements: ");
    for (int i = 0; i < capacity; i++) {
        printf("%d ", dequeue(q));
    }
    printf("\n");

    free(q);
    return 0;
}