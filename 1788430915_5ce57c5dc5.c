#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
    int priority;
} Task;

typedef struct {
    Task tasks[SIZE];
    int front, rear;
} PriorityQueue;

void initQueue(PriorityQueue *pq) {
    pq->front = pq->rear = -1;
}

int isEmpty(PriorityQueue *pq) {
    return pq->front == -1;
}

int isFull(PriorityQueue *pq) {
    return (pq->rear + 1) % SIZE == pq->front;
}

void enqueue(PriorityQueue *pq, Task task) {
    if (isFull(pq)) {
        printf("Queue is full!\n");
        return;
    }
    if (isEmpty(pq)) {
        pq->front = pq->rear = 0;
    } else {
        pq->rear = (pq->rear + 1) % SIZE;
    }
    pq->tasks[pq->rear] = task;
}

Task dequeue(PriorityQueue *pq) {
    if (isEmpty(pq)) {
        printf("Queue is empty!\n");
        Task t = {0, 0};
        return t;
    }
    Task task = pq->tasks[pq->front];
    if (pq->front == pq->rear) {
        pq->front = pq->rear = -1;
    } else {
        pq->front = (pq->front + 1) % SIZE;
    }
    return task;
}

void priorityQueueExample() {
    srand(time(0));
    PriorityQueue pq;
    initQueue(&pq);

    for (int i = 0; i < 5; i++) {
        Task t = {rand() % 100, rand() % 10};
        enqueue(&pq, t);
    }

    printf("Dequeued Tasks:\n");
    while (!isEmpty(&pq)) {
        Task t = dequeue(&pq);
        printf("Value: %d, Priority: %d\n", t.value, t.priority);
    }
}

int main() {
    priorityQueueExample();
    return 0;
}