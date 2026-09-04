#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_BUFFER_SIZE 100

typedef struct {
    int buffer[MAX_BUFFER_SIZE];
    int count;
    int *next_read;
    int *next_write;
} CircularBuffer;

CircularBuffer* get_buffer() {
    static CircularBuffer *instance = NULL;
    if (instance == NULL) {
        instance = (CircularBuffer*)malloc(sizeof(CircularBuffer));
        instance->count = 0;
        instance->next_read = instance->buffer;
        instance->next_write = instance->buffer;
    }
    return instance;
}

void write_buffer(int value) {
    CircularBuffer *cb = get_buffer();
    if (cb->count < MAX_BUFFER_SIZE) {
        *cb->next_write = value;
        cb->next_write = (cb->next_write == cb->buffer + MAX_BUFFER_SIZE - 1) ? cb->buffer : cb->next_write + 1;
        cb->count++;
    }
}

int read_buffer() {
    CircularBuffer *cb = get_buffer();
    if (cb->count > 0) {
        int value = *cb->next_read;
        cb->next_read = (cb->next_read == cb->buffer + MAX_BUFFER_SIZE - 1) ? cb->buffer : cb->next_read + 1;
        cb->count--;
        return value;
    }
    return -1;
}

int main() {
    srand(time(0));
    for (int i = 0; i < 20; i++) {
        int value = rand() % 100;
        write_buffer(value);
        printf("Wrote: %d\n", value);
    }
    for (int i = 0; i < 10; i++) {
        int value = read_buffer();
        if (value != -1) {
            printf("Read: %d\n", value);
        }
    }
    return 0;
}