#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define BUFFER_SIZE 100

typedef struct {
    int data[BUFFER_SIZE];
    int count;
} Buffer;

Buffer* get_buffer() {
    static Buffer* instance = NULL;
    if (instance == NULL) {
        instance = (Buffer*)malloc(sizeof(Buffer));
        instance->count = 0;
    }
    return instance;
}

void add_to_buffer(int value) {
    Buffer* buffer = get_buffer();
    if (buffer->count < BUFFER_SIZE) {
        buffer->data[buffer->count++] = value;
    } else {
        printf("Buffer is full!\n");
    }
}

void print_buffer() {
    Buffer* buffer = get_buffer();
    printf("Buffer contents: ");
    for (int i = 0; i < buffer->count; i++) {
        printf("%d ", buffer->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        add_to_buffer(rand() % 100);
    }
    print_buffer();
    return 0;
}