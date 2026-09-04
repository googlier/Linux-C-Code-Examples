#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(type) \
    static type* instance = NULL; \
    type* getInstance() { \
        if (instance == NULL) { \
            instance = (type*)malloc(sizeof(type)); \
            if (instance == NULL) { \
                fprintf(stderr, "Memory allocation failed\n"); \
                exit(1); \
            } \
        } \
        return instance; \
    }

typedef struct {
    int value;
} Counter;

SINGLETON_INSTANCE(Counter)

void increment(Counter* counter) {
    counter->value++;
}

int getValue(Counter* counter) {
    return counter->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Counter* counter = getInstance();
    increment(counter);
    counter->value += randomValue;

    printf("Final Value: %d\n", getValue(counter));

    free(counter);

    return 0;
}