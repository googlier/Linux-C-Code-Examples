#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int size;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;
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
    queue->size++;
}

int dequeue(Queue* queue) {
    if (queue->head == NULL) {
        return -1; // Queue is empty
    }
    Node* temp = queue->head;
    int data = temp->data;
    queue->head = temp->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(temp);
    queue->size--;
    return data;
}

void printQueue(Queue* queue) {
    Node* current = queue->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue* queue = createQueue();
    for (int i = 0; i < SIZE; i++) {
        enqueue(queue, rand() % 100);
    }
    printf("Original Queue: ");
    printQueue(queue);
    for (int i = 0; i < SIZE / 2; i++) {
        int data = dequeue(queue);
        printf("Dequeued: %d\n", data);
    }
    printf("Remaining Queue: ");
    printQueue(queue);
    return 0;
}