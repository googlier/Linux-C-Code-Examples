#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 1024

typedef struct {
    int data[MAX_BUFFER_SIZE];
    int size;
} Buffer;

Buffer* bufferInstance = NULL;

Buffer* getInstance() {
    if (bufferInstance == NULL) {
        bufferInstance = (Buffer*)malloc(sizeof(Buffer));
        if (bufferInstance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        bufferInstance->size = 0;
    }
    return bufferInstance;
}

void addData(int value) {
    Buffer* buffer = getInstance();
    if (buffer->size < MAX_BUFFER_SIZE) {
        buffer->data[buffer->size++] = value;
    } else {
        fprintf(stderr, "Buffer overflow\n");
    }
}

int getData(int index) {
    Buffer* buffer = getInstance();
    if (index >= 0 && index < buffer->size) {
        return buffer->data[index];
    } else {
        fprintf(stderr, "Invalid index\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    addData(randomValue);
    printf("Added value: %d\n", randomValue);
    int retrievedValue = getData(0);
    printf("Retrieved value: %d\n", retrievedValue);
    return 0;
}