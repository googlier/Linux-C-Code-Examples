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

int isEmpty(Queue* q) {
    return q->head == NULL;
}

void enqueue(Queue* q, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (isEmpty(q)) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

Data dequeue(Queue* q) {
    if (isEmpty(q)) {
        exit(EXIT_FAILURE);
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

void printQueue(Queue* q) {
    Node* current = q->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Queue q;
    initQueue(&q);

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % 100};
        enqueue(&q, data);
    }

    printQueue(&q);

    while (!isEmpty(&q)) {
        Data data = dequeue(&q);
        printf("Dequeued: %d\n", data.value);
    }

    return 0;
}