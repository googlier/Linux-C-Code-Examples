#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
#define MAX_OBJECTS 100

typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

void addData(int value) {
    if (getInstance()->count < MAX_OBJECTS) {
        getInstance()->data[getInstance()->count++] = value;
    }
}

int getData(int index) {
    if (index >= 0 && index < getInstance()->count) {
        return getInstance()->data[index];
    }
    return -1; // Error value
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        addData(rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Data at index %d: %d\n", i, getData(i));
    }

    return 0;
}