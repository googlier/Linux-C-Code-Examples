#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->count = 0;
    return queue;
}

int isEmpty(Queue* queue) {
    return queue->count == 0;
}

int isFull(Queue* queue) {
    return queue->count == SIZE;
}

void enqueue(Queue* queue, int item) {
    if (isFull(queue)) {
        printf("Queue is full!\n");
        return;
    }
    queue->data[queue->count++] = item;
}

int dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        printf("Queue is empty!\n");
        return -1;
    }
    int item = queue->data[0];
    for (int i = 0; i < queue->count - 1; i++) {
        queue->data[i] = queue->data[i + 1];
    }
    queue->count--;
    return item;
}

void display(Queue* queue) {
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
    Queue* queue = createQueue();

    for (int i = 0; i < 5; i++) {
        enqueue(queue, rand() % 100);
    }

    display(queue);

    for (int i = 0; i < 3; i++) {
        dequeue(queue);
    }

    display(queue);

    free(queue);
    return 0;
}