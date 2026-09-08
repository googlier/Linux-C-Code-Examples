#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100

typedef struct {
    int value;
    int *data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(MAX * sizeof(int));
        for (int i = 0; i < MAX; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.value = 0;
        initialized = 1;
    }
    return &instance;
}

int getValue() {
    Singleton* instance = getInstance();
    instance->value = rand() % 100;
    return instance->value;
}

// Problem: Implement a program that generates a random number and
// stores it in a singleton instance. The program should provide a function
// to retrieve the stored value.

int main() {
    srand(time(0));
    int value = getValue();
    printf("Random value: %d\n", value);
    return 0;
}