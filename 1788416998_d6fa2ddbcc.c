#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int size;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->head = q->tail = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue* q, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (q->tail) {
        q->tail->next = newNode;
    }
    q->tail = newNode;
    if (q->head == NULL) {
        q->head = q->tail;
    }
    q->size++;
}

int dequeue(Queue* q) {
    if (q->head == NULL) {
        printf("Queue is empty\n");
        return -1;
    }
    Node* temp = q->head;
    int value = temp->data;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    q->size--;
    return value;
}

int main() {
    srand(time(0));
    Queue* q = createQueue();

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int randomValue = rand() % 100;
        enqueue(q, randomValue);
    }

    printf("Dequeued values:\n");
    while (q->head != NULL) {
        printf("%d ", dequeue(q));
    }

    free(q);
    return 0;
}