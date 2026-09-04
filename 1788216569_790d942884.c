#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_VALUE 100

typedef struct {
    int value;
    int *array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.array = (int*)malloc(MAX_VALUE * sizeof(int));
        for (int i = 0; i < MAX_VALUE; i++) {
            instance.array[i] = rand() % 1000;
        }
        instance.value = 0;
        initialized = 1;
    }
    return &instance;
}

void updateValue(int value) {
    Singleton *instance = getInstance();
    if (value > instance->value) {
        instance->value = value;
    }
}

void printMaxValue() {
    Singleton *instance = getInstance();
    printf("Maximum Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int randomValue = rand() % 1000;
        updateValue(randomValue);
    }

    printMaxValue();

    return 0;
}