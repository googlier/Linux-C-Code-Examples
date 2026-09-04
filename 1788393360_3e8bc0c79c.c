#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_SIZE 100

typedef struct {
    int arr[MAX_SIZE];
    int size;
} Buffer;

Buffer* getBufferInstance() {
    static Buffer* instance = NULL;
    if (instance == NULL) {
        instance = (Buffer*)malloc(sizeof(Buffer));
        instance->size = 0;
    }
    return instance;
}

void addElement(int value) {
    Buffer* buffer = getBufferInstance();
    if (buffer->size < MAX_SIZE) {
        buffer->arr[buffer->size++] = value;
    }
}

int getElement(int index) {
    Buffer* buffer = getBufferInstance();
    if (index >= 0 && index < buffer->size) {
        return buffer->arr[index];
    }
    return -1;
}

void freeBufferInstance() {
    Buffer* instance = getBufferInstance();
    free(instance);
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        addElement(rand() % 100);
    }
    for (int i = 0; i < 10; i++) {
        printf("%d ", getElement(i));
    }
    printf("\n");
    freeBufferInstance();
    return 0;
}