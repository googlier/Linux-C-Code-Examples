#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int size;
} Queue;

Queue* createQueue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->head = q->tail = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue *q, int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (q->tail) {
        q->tail->next = newNode;
    }
    q->tail = newNode;
    if (!q->head) {
        q->head = newNode;
    }
    q->size++;
}

int dequeue(Queue *q) {
    if (!q->head) {
        return -1;
    }
    Node *temp = q->head;
    int data = temp->data;
    q->head = q->head->next;
    if (!q->head) {
        q->tail = NULL;
    }
    free(temp);
    q->size--;
    return data;
}

int main() {
    srand(time(0));
    Queue *q = createQueue();
    for (int i = 0; i < 10; i++) {
        enqueue(q, rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    free(q);
    return 0;
}