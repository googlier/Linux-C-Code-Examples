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

void initQueue(Queue* q) {
    q->head = q->tail = NULL;
}

int isEmpty(Queue* q) {
    return q->head == NULL;
}

void enqueue(Queue* q, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (isEmpty(q)) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        fprintf(stderr, "Queue is empty\n");
        return -1;
    }
    Node* temp = q->head;
    int value = temp->data;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return value;
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 10; i++) {
        enqueue(&q, rand() % 100);
    }

    while (!isEmpty(&q)) {
        printf("%d ", dequeue(&q));
    }

    return 0;
}