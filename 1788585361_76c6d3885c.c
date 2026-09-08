#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.count = 0;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->count < ARRAY_SIZE) {
        instance->data[instance->count++] = value;
    }
}

int getData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->count) {
        return instance->data[index];
    }
    return -1; // Error value
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        addData(rand() % 100);
    }
    printf("Random Value: %d\n", getData(rand() % ARRAY_SIZE));
    return 0;
}