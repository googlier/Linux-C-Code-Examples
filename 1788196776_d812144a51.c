#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % ARRAY_SIZE;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategyA(int* array) {
    printf("Strategy A: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i] + 1);
    }
    printf("\n");
}

void strategyB(int* array) {
    printf("Strategy B: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i] * 2);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { {strategyA}, {strategyB} };
    int strategyIndex = rand() % 2;
    strategies[strategyIndex].execute(array);

    return 0;
}