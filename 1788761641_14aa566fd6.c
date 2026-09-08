#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *front;
    Node *rear;
} Queue;

Queue* createQueue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

int isEmpty(Queue *q) {
    return (q->front == NULL);
}

void enQueue(Queue *q, int item) {
    Node *temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    q->rear->next = temp;
    q->rear = temp;
}

int deQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return INT_MIN;
    }
    Node *temp = q->front;
    int item = temp->data;
    q->front = q->front->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(temp);
    return item;
}

int main() {
    srand(time(NULL));
    Queue *q = createQueue();
    int i, item;

    for (i = 0; i < 10; i++) {
        item = rand() % MAX;
        enQueue(q, item);
        printf("Enqueued %d\n", item);
    }

    for (i = 0; i < 10; i++) {
        item = deQueue(q);
        printf("Dequeued %d\n", item);
    }

    return 0;
}