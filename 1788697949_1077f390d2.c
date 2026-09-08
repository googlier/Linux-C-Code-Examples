#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

void enqueue(Queue* queue, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    if (queue->tail != NULL) {
        queue->tail->next = newNode;
    }
    queue->tail = newNode;
    if (queue->head == NULL) {
        queue->head = newNode;
    }
}

int dequeue(Queue* queue) {
    if (queue->head == NULL) {
        printf("Queue is empty\n");
        return -1;
    }
    Node* temp = queue->head;
    int value = temp->value;
    queue->head = temp->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(temp);
    return value;
}

int main() {
    Queue queue;
    queue.head = NULL;
    queue.tail = NULL;

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        enqueue(&queue, rand() % 100);
    }

    printf("Dequeued values: ");
    while (queue.head != NULL) {
        printf("%d ", dequeue(&queue));
    }
    printf("\n");

    return 0;
}