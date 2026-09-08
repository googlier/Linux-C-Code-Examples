#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} Queue;

Queue* createQueue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->head = q->tail = NULL;
    return q;
}

int isEmpty(Queue *q) {
    return q->head == NULL;
}

void enqueue(Queue *q, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    if(isEmpty(q)) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

int dequeue(Queue *q) {
    if(isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    Node *temp = q->head;
    int value = temp->value;
    q->head = q->head->next;
    if(q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return value;
}

int main() {
    Queue *q = createQueue();
    srand(time(NULL));
    for(int i = 0; i < 10; i++) {
        enqueue(q, rand() % 100);
    }
    printf("Dequeued elements: ");
    for(int i = 0; i < 10; i++) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    return 0;
}