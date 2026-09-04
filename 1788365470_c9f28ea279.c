#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_BUFFER_SIZE 100

typedef struct {
    int buffer[MAX_BUFFER_SIZE];
    int count;
} Buffer;

Buffer* getBufferInstance() {
    static Buffer instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void addToBuffer(int value) {
    Buffer* buffer = getBufferInstance();
    if (buffer->count < MAX_BUFFER_SIZE) {
        buffer->buffer[buffer->count++] = value;
    } else {
        printf("Buffer overflow\n");
    }
}

void printBuffer() {
    Buffer* buffer = getBufferInstance();
    for (int i = 0; i < buffer->count; i++) {
        printf("%d ", buffer->buffer[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        addToBuffer(rand() % 100);
    }
    printBuffer();
    return 0;
}