#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct Node {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->head = NULL;
    queue->tail = NULL;
    return queue;
}

void enqueue(Queue* queue, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    if (queue->tail) {
        queue->tail->next = newNode;
    }
    queue->tail = newNode;
    if (!queue->head) {
        queue->head = newNode;
    }
}

int dequeue(Queue* queue) {
    if (!queue->head) {
        return -1;
    }
    Node* temp = queue->head;
    int value = temp->value;
    queue->head = queue->head->next;
    if (!queue->head) {
        queue->tail = NULL;
    }
    free(temp);
    return value;
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        enqueue(queue, rand() % 100);
    }
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", dequeue(queue));
    }
    return 0;
}