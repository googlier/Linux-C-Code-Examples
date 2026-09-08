#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static struct Singleton {
    int data;
} *instance = NULL;

struct Singleton* get_instance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->data = data;
        }
    }
    return instance;
}

// Problem: Implement a function to generate random numbers and store them in a circular buffer
#define BUFFER_SIZE 10

struct CircularBuffer {
    int buffer[BUFFER_SIZE];
    int front;
    int rear;
    int count;
};

void init_buffer(struct CircularBuffer *cb) {
    cb->front = cb->rear = -1;
    cb->count = 0;
}

int is_full(struct CircularBuffer *cb) {
    return cb->count == BUFFER_SIZE;
}

int is_empty(struct CircularBuffer *cb) {
    return cb->count == 0;
}

void enqueue(struct CircularBuffer *cb, int value) {
    if (is_full(cb)) {
        cb->front = (cb->front + 1) % BUFFER_SIZE;
    }
    cb->buffer[cb->rear = (cb->rear + 1) % BUFFER_SIZE] = value;
    cb->count++;
}

int dequeue(struct CircularBuffer *cb) {
    int value = -1;
    if (!is_empty(cb)) {
        value = cb->buffer[cb->front];
        cb->front = (cb->front + 1) % BUFFER_SIZE;
        cb->count--;
    }
    return value;
}

int main() {
    srand(time(NULL));
    struct CircularBuffer cb;
    init_buffer(&cb);

    for (int i = 0; i < 15; i++) {
        int random_number = rand() % 100;
        enqueue(&cb, random_number);
        printf("Enqueued: %d\n", random_number);
        if (is_full(&cb)) {
            printf("Buffer is full, dequeuing: %d\n", dequeue(&cb));
        }
    }

    return 0;
}