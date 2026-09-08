#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->head = q->tail = NULL;
    return q;
}

void enqueue(Queue* q, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (q->tail != NULL) {
        q->tail->next = newNode;
    }
    q->tail = newNode;
    if (q->head == NULL) {
        q->head = newNode;
    }
}

int dequeue(Queue* q) {
    if (q->head == NULL) {
        return -1; // Queue is empty
    }
    Node* temp = q->head;
    int data = temp->data;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return data;
}

int main() {
    srand(time(0));
    Queue* q = createQueue();

    for (int i = 0; i < 5; i++) {
        enqueue(q, rand() % 100);
    }

    printf("Dequeued elements: ");
    while (q->head != NULL) {
        printf("%d ", dequeue(q));
    }
    printf("\n");

    return 0;
}