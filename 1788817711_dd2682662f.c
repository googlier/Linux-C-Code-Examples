#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        srand(time(NULL));
        initialized = 1;
    }
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < MAX_SIZE) {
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
    addData(10);
    addData(20);
    addData(30);

    printf("Data at index 0: %d\n", getData(0));
    printf("Data at index 1: %d\n", getData(1));
    printf("Data at index 2: %d\n", getData(2));
    printf("Data at index 3: %d\n", getData(3));

    return 0;
}