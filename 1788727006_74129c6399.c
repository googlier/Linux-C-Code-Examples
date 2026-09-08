#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Buffer;

Buffer* getInstance() {
    static Buffer instance;
    return &instance;
}

void addData(int value) {
    Buffer* buffer = getInstance();
    if (buffer->count < MAX_SIZE) {
        buffer->data[buffer->count++] = value;
    }
}

int getData(int index) {
    Buffer* buffer = getInstance();
    if (index >= 0 && index < buffer->count) {
        return buffer->data[index];
    }
    return -1; // Error
}

int main() {
    srand(time(0));
    int values[10] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

    for (int i = 0; i < 10; i++) {
        addData(values[i]);
    }

    for (int i = 0; i < 10; i++) {
        printf("Value at index %d: %d\n", i, getData(i));
    }

    return 0;
}