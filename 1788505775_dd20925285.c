#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Create a program that generates a sequence of random numbers and stores them in a circular buffer.

#define BUFFER_SIZE 5

typedef struct {
    int buffer[BUFFER_SIZE];
    int front;
    int rear;
} CircularBuffer;

CircularBuffer* createCircularBuffer() {
    CircularBuffer* cb = (CircularBuffer*)malloc(sizeof(CircularBuffer));
    cb->front = cb->rear = -1;
    return cb;
}

void enqueue(CircularBuffer* cb, int value) {
    if ((cb->rear + 1) % BUFFER_SIZE == cb->front) {
        printf("Buffer is full\n");
        return;
    }
    if (cb->front == -1) {
        cb->front = cb->rear = 0;
    } else {
        cb->rear = (cb->rear + 1) % BUFFER_SIZE;
    }
    cb->buffer[cb->rear] = value;
}

int dequeue(CircularBuffer* cb) {
    if (cb->front == -1) {
        printf("Buffer is empty\n");
        return -1;
    }
    int value = cb->buffer[cb->front];
    if (cb->front == cb->rear) {
        cb->front = cb->rear = -1;
    } else {
        cb->front = (cb->front + 1) % BUFFER_SIZE;
    }
    return value;
}

int main() {
    srand(time(0));
    CircularBuffer* cb = createCircularBuffer();
    for (int i = 0; i < 10; i++) {
        enqueue(cb, rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        printf("%d ", dequeue(cb));
    }
    return 0;
}