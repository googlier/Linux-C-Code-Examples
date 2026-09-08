#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % ARRAY_SIZE;
        initialized = 1;
    }

    return &instance;
}

void displaySingletonValue() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int randomIndex = rand() % ARRAY_SIZE;
        printf("Random Index: %d\n", randomIndex);
    }

    displaySingletonValue();

    return 0;
}