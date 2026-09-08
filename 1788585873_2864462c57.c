#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int *data;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int *)malloc(10 * sizeof(int));
        instance.value = 0;
    }
    return &instance;
}

void setValue(Singleton *instance, int value) {
    instance->value = value;
}

int getValue(Singleton *instance) {
    return instance->value;
}

// Problem: Generate and print a random number between 1 and 100
int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    setValue(singleton, rand() % 100 + 1);
    printf("Random Number: %d\n", getValue(singleton));
    free(singleton->data);
    return 0;
}