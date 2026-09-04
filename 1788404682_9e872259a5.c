#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    instance.data = value;
    return &instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* instance = getInstance(randomValue);

    printf("Random value: %d\n", instance->data);

    return 0;
}