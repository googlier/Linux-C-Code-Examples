#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

void enqueue(Queue* q, int val) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = val;
    newNode->next = NULL;
    if (q->tail) {
        q->tail->next = newNode;
    }
    q->tail = newNode;
    if (!q->head) {
        q->head = newNode;
    }
}

int dequeue(Queue* q) {
    if (!q->head) {
        return -1; // Queue is empty
    }
    Node* temp = q->head;
    int val = temp->value;
    q->head = q->head->next;
    if (!q->head) {
        q->tail = NULL;
    }
    free(temp);
    return val;
}

int main() {
    Queue q = {NULL, NULL};
    srand(time(NULL));
    
    for (int i = 0; i < SIZE; i++) {
        enqueue(&q, rand() % 100);
    }
    
    while (q.head) {
        printf("%d ", dequeue(&q));
    }
    
    return 0;
}