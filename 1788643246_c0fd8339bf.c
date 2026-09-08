#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    q->rear->next = temp;
    q->rear = temp;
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

int main() {
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    Queue* q = createQueue();

    printf("Queue size: %d\n", size);
    for (int i = 0; i < size; i++) {
        int item = rand() % 100;
        enqueue(q, item);
        printf("Enqueued: %d\n", item);
    }

    printf("\nDequeued elements:\n");
    while (!isEmpty(q)) {
        int item = dequeue(q);
        printf("Dequeued: %d\n", item);
    }

    free(q);
    return 0;
}