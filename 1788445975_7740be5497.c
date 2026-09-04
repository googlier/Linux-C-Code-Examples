#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int number;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

void initQueue(Queue* queue) {
    queue->head = NULL;
    queue->tail = NULL;
}

void enqueue(Queue* queue, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (queue->tail != NULL) {
        queue->tail->next = newNode;
    }
    queue->tail = newNode;
    if (queue->head == NULL) {
        queue->head = newNode;
    }
}

Data dequeue(Queue* queue) {
    if (queue->head == NULL) {
        Data emptyData = {0};
        return emptyData;
    }
    Node* temp = queue->head;
    Data data = temp->data;
    queue->head = queue->head->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(temp);
    return data;
}

int main() {
    srand(time(NULL));
    Queue queue;
    initQueue(&queue);

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % MAX_NUM};
        enqueue(&queue, data);
    }

    while (queue.head != NULL) {
        Data data = dequeue(&queue);
        printf("Dequeued: %d\n", data.number);
    }

    return 0;
}