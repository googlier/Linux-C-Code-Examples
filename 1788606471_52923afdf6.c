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
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = queue->rear = NULL;
    return queue;
}

void enqueue(Queue* queue, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (queue->rear == NULL) {
        queue->front = queue->rear = newNode;
        return;
    }
    queue->rear->next = newNode;
    queue->rear = newNode;
}

int dequeue(Queue* queue) {
    if (queue->front == NULL) {
        return -1;
    }
    Node* temp = queue->front;
    int data = temp->data;
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    return data;
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();
    int n = rand() % 10 + 1;
    printf("Enqueueing %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        int data = rand() % 100;
        enqueue(queue, data);
        printf("%d ", data);
    }
    printf("\nDequeueing elements:\n");
    while (queue->front != NULL) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");
    return 0;
}