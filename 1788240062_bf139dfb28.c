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

void enqueue(Queue* queue, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = NULL;

    if (queue->tail == NULL) {
        queue->head = queue->tail = newNode;
    } else {
        queue->tail->next = newNode;
        queue->tail = newNode;
    }
}

int dequeue(Queue* queue) {
    if (queue->head == NULL) {
        return -1; // Queue is empty
    }

    Node* temp = queue->head;
    int value = temp->data.value;

    if (queue->head == queue->tail) {
        queue->head = queue->tail = NULL;
    } else {
        queue->head = queue->head->next;
    }

    free(temp);
    return value;
}

void printQueue(Queue* queue) {
    Node* current = queue->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    Queue queue;
    queue.head = queue.tail = NULL;

    srand(time(0));
    for (int i = 0; i < 10; i++) {
        enqueue(&queue, rand() % 100);
    }

    printf("Queue: ");
    printQueue(&queue);

    printf("Dequeued value: %d\n", dequeue(&queue));

    printf("Queue after dequeue: ");
    printQueue(&queue);

    return 0;
}