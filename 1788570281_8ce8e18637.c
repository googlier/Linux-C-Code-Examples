#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    return newNode;
}

typedef struct {
    Node* head;
    Node* tail;
    int size;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->head = queue->tail = NULL;
    queue->size = 0;
    return queue;
}

void enqueue(Queue* queue, int value) {
    Node* newNode = createNode(value);
    if (queue->tail) {
        queue->tail->next = newNode;
    } else {
        queue->head = queue->tail = newNode;
    }
    queue->tail = newNode;
    queue->size++;
}

int dequeue(Queue* queue) {
    if (!queue->head) {
        return -1; // Queue is empty
    }
    Node* temp = queue->head;
    int value = temp->value;
    queue->head = queue->head->next;
    if (!queue->head) {
        queue->tail = NULL;
    }
    free(temp);
    queue->size--;
    return value;
}

int main() {
    srand(time(0));
    Queue* queue = createQueue();
    int size = rand() % 10 + 1;
    for (int i = 0; i < size; i++) {
        enqueue(queue, rand() % 100);
    }
    printf("Queue elements: ");
    for (int i = 0; i < queue->size; i++) {
        printf("%d ", dequeue(queue));
    }
    printf("\n");
    free(queue);
    return 0;
}