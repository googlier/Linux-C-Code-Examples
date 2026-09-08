#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_BUFFER_SIZE 1024

typedef struct {
    int buffer[MAX_BUFFER_SIZE];
    int count;
    int* (*append)(int*, int);
} Buffer;

Buffer* Buffer_new() {
    Buffer* b = (Buffer*)malloc(sizeof(Buffer));
    b->count = 0;
    b->append = Buffer_append;
    return b;
}

int* Buffer_append(int* b, int value) {
    if (b->count < MAX_BUFFER_SIZE) {
        b[b->count++] = value;
    }
    return b;
}

void Buffer_destroy(Buffer* b) {
    free(b);
}

int main() {
    srand(time(NULL));

    Buffer* buffer = Buffer_new();

    for (int i = 0; i < 15; i++) {
        buffer->append(buffer->buffer, rand() % 100);
    }

    printf("Buffer contents:\n");
    for (int i = 0; i < buffer->count; i++) {
        printf("%d ", buffer->buffer[i]);
    }
    printf("\n");

    Buffer_destroy(buffer);

    return 0;
}