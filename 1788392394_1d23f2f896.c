#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *elements;
    int size;
    int capacity;
} Array;

typedef struct {
    Array *array;
    int head;
    int tail;
    int size;
} Queue;

Queue *createQueue(int capacity) {
    Queue *queue = (Queue *)malloc(sizeof(Queue));
    queue->array = (Array *)malloc(capacity * sizeof(Array));
    queue->capacity = capacity;
    queue->head = 0;
    queue->tail = -1;
    queue->size = 0;
    return queue;
}

void enqueue(Queue *queue, Array element) {
    if (queue->size == queue->capacity) {
        printf("Queue is full\n");
        return;
    }
    queue->tail = (queue->tail + 1) % queue->capacity;
    queue->array[queue->tail] = element;
    queue->size++;
}

Array dequeue(Queue *queue) {
    Array element;
    if (queue->size == 0) {
        printf("Queue is empty\n");
        element.size = 0;
        element.capacity = 0;
        element.elements = NULL;
        return element;
    }
    element = queue->array[queue->head];
    queue->head = (queue->head + 1) % queue->capacity;
    queue->size--;
    return element;
}

void destroyQueue(Queue *queue) {
    for (int i = 0; i < queue->size; i++) {
        free(queue->array[i].elements);
    }
    free(queue->array);
    free(queue);
}

int main() {
    srand(time(NULL));
    int capacity = rand() % 10 + 1;
    Queue *queue = createQueue(capacity);

    for (int i = 0; i < capacity; i++) {
        Array array;
        array.size = rand() % 5 + 1;
        array.capacity = array.size;
        array.elements = (int *)malloc(array.capacity * sizeof(int));
        for (int j = 0; j < array.size; j++) {
            array.elements[j] = rand() % 100;
        }
        enqueue(queue, array);
    }

    while (queue->size > 0) {
        Array array = dequeue(queue);
        printf("Dequeued array with %d elements: ", array.size);
        for (int i = 0; i < array.size; i++) {
            printf("%d ", array.elements[i]);
        }
        printf("\n");
        free(array.elements);
    }

    destroyQueue(queue);
    return 0;
}