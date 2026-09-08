#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 20

typedef struct {
    char data[MAX_LENGTH];
} QueueItem;

typedef struct {
    QueueItem *items;
    int front, rear, size;
} Queue;

Queue* createQueue(int capacity) {
    Queue *queue = (Queue*) malloc(sizeof(Queue));
    queue->items = (QueueItem*) malloc(capacity * sizeof(QueueItem));
    queue->front = queue->size = 0;
    queue->rear = capacity - 1;
    return queue;
}

int isFull(Queue *queue) {
    return (queue->size == queue->capacity);
}

int isEmpty(Queue *queue) {
    return (queue->size == 0);
}

void enqueue(Queue *queue, QueueItem item) {
    if (isFull(queue)) return;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->items[queue->rear] = item;
    queue->size = queue->size + 1;
}

QueueItem dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        QueueItem emptyItem = {"", 0};
        return emptyItem;
    }
    QueueItem item = queue->items[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size = queue->size - 1;
    return item;
}

void printQueue(Queue *queue) {
    int i;
    for (i = queue->front; i != queue->rear; i = (i + 1) % queue->capacity)
        printf("%s ", queue->items[i].data);
    printf("%s ", queue->items[i].data);
    printf("\n");
}

int main() {
    int capacity = 5;
    Queue *queue = createQueue(capacity);

    QueueItem item1 = {"Item 1", 0};
    QueueItem item2 = {"Item 2", 0};
    QueueItem item3 = {"Item 3", 0};

    enqueue(queue, item1);
    enqueue(queue, item2);
    enqueue(queue, item3);

    printf("Queue: ");
    printQueue(queue);

    dequeue(queue);
    printf("Queue after dequeue: ");
    printQueue(queue);

    return 0;
}