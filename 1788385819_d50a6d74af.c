#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;

void enqueue(Queue* q, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (q->rear != NULL) {
        q->rear->next = newNode;
    }
    q->rear = newNode;
    if (q->front == NULL) {
        q->front = newNode;
    }
}

int dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty\n");
        return -1;
    }
    Node* temp = q->front;
    int value = temp->data;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return value;
}

int main() {
    srand(time(0));
    Queue q;
    q.front = q.rear = NULL;
    int operations = 10 + rand() % 10;
    for (int i = 0; i < operations; i++) {
        int choice = rand() % 2;
        if (choice == 0) {
            int value = rand() % 100;
            enqueue(&q, value);
            printf("Enqueued: %d\n", value);
        } else {
            int value = dequeue(&q);
            if (value != -1) {
                printf("Dequeued: %d\n", value);
            }
        }
    }
    return 0;
}