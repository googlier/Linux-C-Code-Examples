#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int count;
} Queue;

void initQueue(Queue* queue) {
    queue->head = NULL;
    queue->tail = NULL;
    queue->count = 0;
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
    queue->count++;
}

Data dequeue(Queue* queue) {
    Data data;
    if (queue->head != NULL) {
        Node* temp = queue->head;
        data = temp->data;
        queue->head = queue->head->next;
        if (queue->head == NULL) {
            queue->tail = NULL;
        }
        free(temp);
        queue->count--;
    } else {
        data.value = -1; // Error code for empty queue
    }
    return data;
}

int main() {
    srand(time(NULL));

    Queue myQueue;
    initQueue(&myQueue);

    for (int i = 0; i < 10; i++) {
        Data newData;
        newData.value = rand() % 100;
        enqueue(&myQueue, newData);
    }

    while (myQueue.head != NULL) {
        Data data = dequeue(&myQueue);
        printf("Dequeued: %d\n", data.value);
    }

    return 0;
}