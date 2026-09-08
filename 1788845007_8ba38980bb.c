#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node **elements;
    int front;
    int rear;
    int size;
} Queue;

Queue* createQueue(int capacity) {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->elements = (Node**)malloc(capacity * sizeof(Node*));
    queue->front = 0;
    queue->rear = -1;
    queue->size = 0;
    return queue;
}

int isFull(Queue *queue, int capacity) {
    return queue->size == capacity;
}

int isEmpty(Queue *queue) {
    return queue->size == 0;
}

void enqueue(Queue *queue, Node *element, int capacity) {
    if (isFull(queue, capacity)) {
        printf("Queue is full\n");
        return;
    }
    queue->rear = (queue->rear + 1) % capacity;
    queue->elements[queue->rear] = element;
    queue->size++;
}

Node* dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return NULL;
    }
    Node *element = queue->elements[queue->front];
    queue->front = (queue->front + 1) % queue->size;
    queue->size--;
    return element;
}

void freeQueue(Queue *queue) {
    for (int i = 0; i < queue->size; i++) {
        free(queue->elements[i]);
    }
    free(queue->elements);
    free(queue);
}

int main() {
    srand(time(NULL));
    int capacity = 5;
    Queue *queue = createQueue(capacity);

    for (int i = 0; i < 10; i++) {
        Node *node = (Node*)malloc(sizeof(Node));
        node->value = rand() % MAX_NUM;
        enqueue(queue, node, capacity);
    }

    for (int i = 0; i < 5; i++) {
        Node *node = dequeue(queue);
        if (node != NULL) {
            printf("Dequeued value: %d\n", node->value);
            free(node);
        }
    }

    freeQueue(queue);
    return 0;
}