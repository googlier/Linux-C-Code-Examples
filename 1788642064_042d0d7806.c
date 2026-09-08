#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Element;

typedef struct {
    Element elements[MAX_SIZE];
    int size;
} Array;

typedef struct {
    Array *array;
    int front;
    int rear;
} Queue;

Queue* createQueue() {
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->array = (Array*)malloc(sizeof(Array));
    queue->array->size = 0;
    queue->front = queue->rear = -1;
    return queue;
}

int isFull(Queue *queue) {
    return (queue->front == 0 && queue->rear == MAX_SIZE - 1) || (queue->front == queue->rear + 1);
}

int isEmpty(Queue *queue) {
    return queue->front == -1;
}

void enqueue(Queue *queue, int item) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % MAX_SIZE;
    }
    queue->array->elements[queue->rear].value = item;
}

int dequeue(Queue *queue) {
    int item;
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return -1;
    }
    item = queue->array->elements[queue->front].value;
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % MAX_SIZE;
    }
    return item;
}

void printQueue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        return;
    }
    int i = queue->front;
    printf("Queue: ");
    do {
        printf("%d ", queue->array->elements[i].value);
        i = (i + 1) % MAX_SIZE;
    } while (i != (queue->rear + 1) % MAX_SIZE);
    printf("\n");
}

int main() {
    srand(time(0));
    Queue *queue = createQueue();
    for (int i = 0; i < 10; i++) {
        enqueue(queue, rand() % 100);
    }
    printQueue(queue);
    for (int i = 0; i < 5; i++) {
        printf("Dequeued: %d\n", dequeue(queue));
    }
    printQueue(queue);
    free(queue->array);
    free(queue);
    return 0;
}