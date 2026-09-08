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
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->head = NULL;
    queue->tail = NULL;
    return queue;
}

void enqueue(Queue* queue, Data data) {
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

Data dequeue(Queue* queue) {
    if (queue->head == NULL) {
        Data emptyData = {0};
        return emptyData;
    }
    Data data = queue->head->data;
    Node* temp = queue->head;
    queue->head = queue->head->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(temp);
    return data;
}

int isEmpty(Queue* queue) {
    return queue->head == NULL;
}

void destroyQueue(Queue* queue) {
    Node* current = queue->head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    free(queue);
}

int main() {
    srand(time(0));
    Queue* queue = createQueue();

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % 100};
        enqueue(queue, data);
    }

    while (!isEmpty(queue)) {
        Data data = dequeue(queue);
        printf("%d ", data.value);
    }

    destroyQueue(queue);

    return 0;
}