#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define BUFFER_SIZE 100

typedef struct {
    int data[BUFFER_SIZE];
    int count;
    int head;
    int tail;
    int full;
} Buffer;

Buffer* get_buffer() {
    static Buffer buffer = {0};
    static Buffer* instance = NULL;

    if (instance == NULL) {
        instance = &buffer;
    }

    return instance;
}

void enqueue(int value) {
    Buffer* buffer = get_buffer();
    if (buffer->full) {
        printf("Buffer is full!\n");
        return;
    }

    buffer->data[buffer->tail] = value;
    buffer->tail = (buffer->tail + 1) % BUFFER_SIZE;
    buffer->count++;
    if (buffer->count == BUFFER_SIZE) {
        buffer->full = 1;
    }
}

int dequeue() {
    Buffer* buffer = get_buffer();
    if (buffer->count == 0) {
        printf("Buffer is empty!\n");
        return -1;
    }

    int value = buffer->data[buffer->head];
    buffer->head = (buffer->head + 1) % BUFFER_SIZE;
    buffer->count--;
    buffer->full = 0;
    return value;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        enqueue(rand() % 100);
        printf("Enqueued: %d\n", rand() % 100);
    }

    for (int i = 0; i < 20; i++) {
        int value = dequeue();
        if (value != -1) {
            printf("Dequeued: %d\n", value);
        }
    }

    return 0;
}