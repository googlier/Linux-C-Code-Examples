#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void sortStrategy(int* array) {
    qsort(array, ARRAY_SIZE, sizeof(int), (int (*)(const void *, const void *))strcmp);
}

void printStrategy(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = sortStrategy;

    strategy->execute(singleton->array);
    printStrategy(singleton->array);

    free(singleton->array);
    free(strategy);

    return 0;
}