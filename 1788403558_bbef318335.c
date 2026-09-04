#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node *array[SIZE];
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue *queue = (Queue*) malloc(sizeof(Queue));
    queue->front = -1;
    queue->rear = -1;
    return queue;
}

int isEmpty(Queue *queue) {
    return queue->front == -1;
}

void enqueue(Queue *queue, Node *node) {
    if (isEmpty(queue)) {
        queue->front = queue->rear = 0;
    } else {
        queue->rear++;
    }
    queue->array[queue->rear] = node;
}

Node* dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        return NULL;
    }
    Node *node = queue->array[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front++;
    }
    return node;
}

int main() {
    srand(time(0));
    Queue *queue = createQueue();

    for (int i = 0; i < SIZE; i++) {
        Node *node = (Node*) malloc(sizeof(Node));
        node->data = rand() % 100;
        enqueue(queue, node);
    }

    while (!isEmpty(queue)) {
        Node *node = dequeue(queue);
        printf("%d ", node->data);
        free(node);
    }

    free(queue);
    return 0;
}