#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

void initQueue(Queue *queue) {
    queue->count = 0;
}

int isEmpty(Queue *queue) {
    return queue->count == 0;
}

int isFull(Queue *queue) {
    return queue->count == SIZE;
}

void enqueue(Queue *queue, int value) {
    if (isFull(queue)) {
        printf("Queue is full!\n");
        exit(1);
    }
    queue->data[queue->count++] = value;
}

int dequeue(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        exit(1);
    }
    int value = queue->data[0];
    for (int i = 1; i < queue->count; i++) {
        queue->data[i - 1] = queue->data[i];
    }
    queue->count--;
    return value;
}

void display(Queue *queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return;
    }
    printf("Queue: ");
    for (int i = 0; i < queue->count; i++) {
        printf("%d ", queue->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Queue queue;
    initQueue(&queue);

    for (int i = 0; i < 15; i++) {
        enqueue(&queue, rand() % 100);
        display(&queue);
    }

    for (int i = 0; i < 5; i++) {
        dequeue(&queue);
        display(&queue);
    }

    return 0;
}