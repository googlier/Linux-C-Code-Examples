#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
    int *array;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    static int initialized = 0;

    if (!initialized) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->array = (int*)malloc(MAX_VALUE * sizeof(int));
        for (int i = 0; i < MAX_VALUE; i++) {
            instance->array[i] = rand() % 100;
        }
        instance->value = instance->array[0];
        initialized = 1;
    }

    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void Strategy1(int *value) {
    *value = *value * 2;
}

void Strategy2(int *value) {
    *value = *value / 2;
}

Strategy* getStrategy(int type) {
    if (type == 1) {
        return (Strategy*)Strategy1;
    } else {
        return (Strategy*)Strategy2;
    }
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    Strategy *strategy = getStrategy(rand() % 2 + 1);

    int value = singleton->value;
    strategy->execute(&value);

    printf("Original Value: %d\n", singleton->value);
    printf("Modified Value: %d\n", value);

    free(singleton->array);
    free(singleton);

    return 0;
}