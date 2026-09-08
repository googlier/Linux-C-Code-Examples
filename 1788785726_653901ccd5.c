#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int count;
} Queue;

Queue* createQueue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->head = q->tail = NULL;
    q->count = 0;
    return q;
}

void enqueue(Queue *q, int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (q->tail != NULL) {
        q->tail->next = newNode;
    }
    q->tail = newNode;
    if (q->head == NULL) {
        q->head = newNode;
    }
    q->count++;
}

int dequeue(Queue *q) {
    if (q->head == NULL) {
        return -1;
    }
    Node *temp = q->head;
    int data = temp->data;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    q->count--;
    return data;
}

int isEmpty(Queue *q) {
    return (q->count == 0);
}

int main() {
    srand(time(NULL));
    Queue *q = createQueue();
    int operations = rand() % 10 + 5;
    for (int i = 0; i < operations; i++) {
        if (rand() % 2 == 0 && !isEmpty(q)) {
            printf("Dequeued: %d\n", dequeue(q));
        } else {
            int value = rand() % 100;
            printf("Enqueued: %d\n", value);
            enqueue(q, value);
        }
    }
    free(q);
    return 0;
}