#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Design Pattern: Singleton

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Buffer;

Buffer* getBuffer() {
    static Buffer* instance = NULL;
    if (instance == NULL) {
        instance = (Buffer*)malloc(sizeof(Buffer));
        instance->size = 0;
    }
    return instance;
}

void addData(int value) {
    Buffer* buffer = getBuffer();
    if (buffer->size < MAX_SIZE) {
        buffer->data[buffer->size++] = value;
    }
}

void printBuffer() {
    Buffer* buffer = getBuffer();
    for (int i = 0; i < buffer->size; i++) {
        printf("%d ", buffer->data[i]);
    }
    printf("\n");
}

int main() {
    addData(10);
    addData(20);
    addData(30);
    printBuffer();
    return 0;
}