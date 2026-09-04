#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* front;
    Node* rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue* q, int item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = temp;
        return;
    }
    q->rear->next = temp;
    q->rear = temp;
}

int dequeue(Queue* q) {
    if (q->front == NULL) {
        return -1;
    }
    Node* temp = q->front;
    int item = temp->data;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return item;
}

int is_empty(Queue* q) {
    return q->front == NULL;
}

int main() {
    Queue* q = createQueue();
    int data;
    while (1) {
        printf("Enter data (or -1 to quit): ");
        scanf("%d", &data);
        if (data == -1) {
            break;
        }
        enqueue(q, data);
    }
    printf("Dequeued elements: ");
    while (!is_empty(q)) {
        printf("%d ", dequeue(q));
    }
    printf("\n");
    return 0;
}