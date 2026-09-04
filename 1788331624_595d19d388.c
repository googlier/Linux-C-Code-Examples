#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 100

typedef struct Buffer {
    int data[MAX_BUFFER_SIZE];
    int count;
} Buffer;

Buffer* getInstance() {
    static Buffer instance;
    return &instance;
}

void push(int value) {
    Buffer* buffer = getInstance();
    if (buffer->count < MAX_BUFFER_SIZE) {
        buffer->data[buffer->count++] = value;
    }
}

int pop() {
    Buffer* buffer = getInstance();
    if (buffer->count > 0) {
        return buffer->data[--buffer->count];
    }
    return -1;
}

// Problem: Implement a producer-consumer problem using a buffer and the Singleton design pattern
int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        push(rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        printf("%d\n", pop());
    }
    return 0;
}