#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int next;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        instance.next = 0;
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 1000;
        }
        initialized = 1;
    }
    return &instance;
}

int getValue(int index) {
    Singleton *instance = getInstance();
    if (index >= instance->size || index < 0) {
        return -1;
    }
    return instance->data[index];
}

int main() {
    srand(time(0));
    int index = rand() % ARRAY_SIZE;
    int value = getValue(index);
    printf("Value at index %d is %d\n", index, value);
    return 0;
}