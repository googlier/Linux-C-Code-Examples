#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Design Pattern: Singleton
// Ensures a class has only one instance and provides a global point of access to it.

typedef struct {
    int* data;
    int size;
    int index;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
        instance.index = 0;
    }
    return &instance;
}

void resetIndex() {
    getInstance()->index = 0;
}

int getNextValue() {
    Singleton* instance = getInstance();
    if (instance->index >= instance->size) {
        return -1; // End of data
    }
    return instance->data[instance->index++];
}

int main() {
    srand(time(NULL));
    resetIndex();

    while (1) {
        int value = getNextValue();
        if (value == -1) {
            break;
        }
        printf("%d ", value);
    }

    return 0;
}