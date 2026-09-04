#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define BUFFER_SIZE 100

typedef struct {
    int data[BUFFER_SIZE];
    int count;
    int index;
} Buffer;

Buffer* get_buffer() {
    static Buffer instance;
    return &instance;
}

void add_data(int value) {
    Buffer* buffer = get_buffer();
    if (buffer->count < BUFFER_SIZE) {
        buffer->data[buffer->count++] = value;
    } else {
        printf("Buffer full!\n");
    }
}

void print_buffer() {
    Buffer* buffer = get_buffer();
    for (int i = 0; i < buffer->count; i++) {
        printf("%d ", buffer->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        add_data(rand() % 100);
    }
    print_buffer();
    return 0;
}