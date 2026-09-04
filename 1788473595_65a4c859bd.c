#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

void initQueue(Queue* queue) {
    queue->head = queue->tail = NULL;
}

void enqueue(Queue* queue, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = NULL;

    if (queue->tail) {
        queue->tail->next = newNode;
    }
    queue->tail = newNode;

    if (!queue->head) {
        queue->head = queue->tail;
    }
}

int dequeue(Queue* queue) {
    if (!queue->head) {
        printf("Queue is empty\n");
        return -1;
    }

    Node* temp = queue->head;
    int value = temp->data.value;

    queue->head = queue->head->next;

    if (!queue->head) {
        queue->tail = NULL;
    }

    free(temp);
    return value;
}

void printQueue(Queue* queue) {
    Node* current = queue->head;
    while (current) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Queue queue;
    initQueue(&queue);

    for (int i = 0; i < SIZE; i++) {
        enqueue(&queue, rand() % 100);
    }

    printf("Original Queue: ");
    printQueue(&queue);

    for (int i = 0; i < SIZE / 2; i++) {
        dequeue(&queue);
    }

    printf("Queue after removing first %d elements: ", SIZE / 2);
    printQueue(&queue);

    return 0;
}