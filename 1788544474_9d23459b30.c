#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    int size;
} Queue;

void initQueue(Queue* q) {
    q->head = q->tail = NULL;
    q->size = 0;
}

void enqueue(Queue* q, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (q->tail != NULL) {
        q->tail->next = newNode;
    }
    q->tail = newNode;
    if (q->head == NULL) {
        q->head = newNode;
    }
    q->size++;
}

Data dequeue(Queue* q) {
    Data data = {0};
    if (q->head != NULL) {
        Node* temp = q->head;
        data = temp->data;
        q->head = q->head->next;
        if (q->head == NULL) {
            q->tail = NULL;
        }
        free(temp);
        q->size--;
    }
    return data;
}

int isEmpty(Queue* q) {
    return q->head == NULL;
}

int main() {
    Queue q;
    initQueue(&q);
    Data data1 = {10};
    Data data2 = {20};
    enqueue(&q, data1);
    enqueue(&q, data2);
    while (!isEmpty(&q)) {
        Data data = dequeue(&q);
        printf("Dequeued: %d\n", data.value);
    }
    return 0;
}