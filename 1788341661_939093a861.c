#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int data;
} Item;

typedef struct {
    Item* items;
    int front, rear, size;
} Queue;

Queue* createQueue(int size) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->items = (Item*)malloc(size * sizeof(Item));
    queue->front = queue->rear = -1;
    queue->size = size;
    return queue;
}

int isFull(Queue* queue) {
    return ((queue->rear + 1) % queue->size == queue->front);
}

int isEmpty(Queue* queue) {
    return (queue->front == -1);
}

void enqueue(Queue* queue, Item item) {
    if (isFull(queue)) {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty(queue)) {
        queue->front = queue->rear = 0;
    } else {
        queue->rear = (queue->rear + 1) % queue->size;
    }
    queue->items[queue->rear] = item;
}

Item dequeue(Queue* queue) {
    Item item;
    if (isEmpty(queue)) {
        printf("Queue is empty\n");
        item.data = -1;
        return item;
    }
    item = queue->items[queue->front];
    if (queue->front == queue->rear) {
        queue->front = queue->rear = -1;
    } else {
        queue->front = (queue->front + 1) % queue->size;
    }
    return item;
}

void shuffleArray(Item* array, int size) {
    srand(time(0));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    Item array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i].data = i;
    }
    shuffleArray(array, ARRAY_SIZE);

    Queue* queue = createQueue(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        enqueue(queue, array[i]);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Item item = dequeue(queue);
        printf("%d ", item.data);
    }

    free(queue->items);
    free(queue);
    return 0;
}