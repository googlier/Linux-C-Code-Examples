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

    if (q->front == q->rear) {
        q->front = q->rear = NULL;
    } else {
        q->front = q->front->next;
    }

    free(temp);
    return item;
}

int isFull(Queue* q) {
    Node* temp = (Node*)malloc(sizeof(Node));
    int result = temp ? 1 : 0;
    free(temp);
    return result;
}

int main() {
    srand(time(0));
    Queue* q = createQueue();
    int n = rand() % MAX + 1;

    for (int i = 0; i < n; i++) {
        enqueue(q, rand() % 100);
    }

    printf("Dequeued items: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", dequeue(q));
    }

    printf("\n");

    return 0;
}