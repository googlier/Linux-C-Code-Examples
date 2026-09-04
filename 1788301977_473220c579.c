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

void enqueue(Queue* q, int data) {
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

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        return -1; // Error: Queue is empty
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

void printQueue(Queue* q) {
    Node* current = q->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Queue q;
    initQueue(&q);
    for (int i = 0; i < 10; i++) {
        enqueue(&q, rand() % 100);
    }
    printf("Queue: ");
    printQueue(&q);
    printf("Dequeued: %d\n", dequeue(&q));
    printf("Queue after dequeue: ");
    printQueue(&q);
    return 0;
}