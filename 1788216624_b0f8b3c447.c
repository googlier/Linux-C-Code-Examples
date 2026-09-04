#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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

void enqueue(Queue* q, int item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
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
    int item = temp->data;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return item;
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
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    Queue* q = createQueue();

    printf("Enqueueing %d elements...\n", size);
    for (int i = 0; i < size; i++) {
        int item = rand() % 100;
        enqueue(q, item);
        printf("%d ", item);
    }
    printf("\n");

    printf("Dequeueing elements...\n");
    while (!isEmpty(q)) {
        printf("%d ", dequeue(q));
    }
    printf("\n");

    freeQueue(q);
    return 0;
}