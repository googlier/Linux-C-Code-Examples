#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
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

void enqueue(Queue* queue, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (queue->tail == NULL) {
        queue->head = newNode;
        queue->tail = newNode;
    } else {
        queue->tail->next = newNode;
        queue->tail = newNode;
    }
}

int dequeue(Queue* queue) {
    if (queue->head == NULL) {
        return -1;
    }

    Node* temp = queue->head;
    int data = temp->data;

    if (queue->head == queue->tail) {
        queue->head = NULL;
        queue->tail = NULL;
    } else {
        queue->head = queue->head->next;
    }

    free(temp);
    return data;
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();

    for (int i = 0; i < 10; i++) {
        enqueue(queue, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (queue->head != NULL) {
        printf("%d ", dequeue(queue));
    }

    free(queue);
    return 0;
}