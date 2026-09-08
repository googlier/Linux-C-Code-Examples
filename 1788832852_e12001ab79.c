#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[SIZE];
    int index;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {{0}, 0, 0};
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < SIZE) {
        instance->data[instance->count++] = value;
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < SIZE; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    return 0;
}