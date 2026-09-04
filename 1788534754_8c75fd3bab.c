#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int size;
} Queue;

void initQueue(Queue* queue) {
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
}

void enqueue(Queue* queue, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    if (queue->tail != NULL) {
        queue->tail->next = newNode;
    }
    queue->tail = newNode;
    if (queue->head == NULL) {
        queue->head = newNode;
    }
    queue->size++;
}

int dequeue(Queue* queue) {
    if (queue->head == NULL) {
        return -1;
    }
    Node* temp = queue->head;
    int value = temp->value;
    queue->head = queue->head->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(temp);
    queue->size--;
    return value;
}

int main() {
    srand(time(NULL));
    Queue q;
    initQueue(&q);
    for (int i = 0; i < 10; i++) {
        enqueue(&q, rand() % 100);
    }
    printf("Dequeued: %d\n", dequeue(&q));
    return 0;
}