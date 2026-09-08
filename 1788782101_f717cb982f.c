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

void initQueue(Queue* q) {
    q->head = q->tail = NULL;
}

void enqueue(Queue* q, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (q->tail == NULL) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

Data dequeue(Queue* q) {
    if (q->head == NULL) {
        exit(1);
    }
    Node* temp = q->head;
    Data data = temp->data;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return data;
}

int main() {
    srand(time(0));
    Queue q;
    initQueue(&q);
    for (int i = 0; i < 5; i++) {
        Data data = {rand() % 100};
        enqueue(&q, data);
    }
    while (q.head != NULL) {
        Data data = dequeue(&q);
        printf("%d ", data.value);
    }
    printf("\n");
    return 0;
}