#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
    int priority;
} Task;

typedef struct Node {
    Task data;
    struct Node* next;
} Node;

typedef struct {
    Node* front;
    Node* rear;
} PriorityQueue;

void initPriorityQueue(PriorityQueue* pq) {
    pq->front = pq->rear = NULL;
}

int isEmpty(PriorityQueue* pq) {
    return pq->front == NULL;
}

void enqueue(PriorityQueue* pq, Task task) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = task;
    newNode->next = NULL;

    if (isEmpty(pq) || task.priority < pq->front->data.priority) {
        newNode->next = pq->front;
        pq->front = newNode;
    } else {
        Node* current = pq->front;
        while (current->next != NULL && current->next->data.priority <= task.priority) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }

    if (pq->rear == NULL || pq->rear->data.priority <= task.priority) {
        pq->rear = newNode;
    }
}

Task dequeue(PriorityQueue* pq) {
    if (isEmpty(pq)) {
        Task emptyTask = {0, 0};
        return emptyTask;
    }

    Node* temp = pq->front;
    Task task = temp->data;
    pq->front = pq->front->next;

    if (pq->front == NULL) {
        pq->rear = NULL;
    }

    free(temp);
    return task;
}

int main() {
    srand(time(0));
    PriorityQueue pq;
    initPriorityQueue(&pq);

    for (int i = 0; i < MAX_SIZE; i++) {
        Task task = {i, rand() % 10};
        enqueue(&pq, task);
    }

    while (!isEmpty(&pq)) {
        Task task = dequeue(&pq);
        printf("Dequeued: Value = %d, Priority = %d\n", task.value, task.priority);
    }

    return 0;
}