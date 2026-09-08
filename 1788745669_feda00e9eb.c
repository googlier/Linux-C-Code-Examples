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

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = queue->rear = NULL;
    return queue;
}

void enqueue(Queue* queue, int item) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->data = item;
    temp->next = NULL;
    if (queue->rear == NULL) {
        queue->front = queue->rear = temp;
        return;
    }
    queue->rear->next = temp;
    queue->rear = temp;
}

int dequeue(Queue* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty\n");
        return -1;
    }
    Node* temp = queue->front;
    int item = temp->data;
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    return item;
}

int isFull(Queue* queue) {
    Node* temp = (Node*)malloc(sizeof(Node));
    if (temp == NULL) {
        free(temp);
        return 1;
    }
    free(temp);
    return 0;
}

void display(Queue* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty\n");
        return;
    }
    Node* current = queue->front;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue* queue = createQueue();
    for (int i = 0; i < 10; i++) {
        int item = rand() % 100;
        enqueue(queue, item);
    }
    printf("Queue elements: ");
    display(queue);
    for (int i = 0; i < 5; i++) {
        printf("Dequeued element: %d\n", dequeue(queue));
    }
    printf("Remaining queue elements: ");
    display(queue);
    return 0;
}