#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Buffer;

Buffer* BufferSingletonCreate() {
    static Buffer *instance = NULL;
    if (instance == NULL) {
        instance = (Buffer*)malloc(sizeof(Buffer));
        instance->data = (int*)malloc(MAX_SIZE * sizeof(int));
        instance->size = 0;
    }
    return instance;
}

void BufferSingletonAdd(int value) {
    Buffer *instance = BufferSingletonCreate();
    if (instance->size < MAX_SIZE) {
        instance->data[instance->size++] = value;
    }
}

void BufferSingletonPrint() {
    Buffer *instance = BufferSingletonCreate();
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        BufferSingletonAdd(rand() % 100);
    }
    BufferSingletonPrint();
    return 0;
}