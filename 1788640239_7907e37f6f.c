#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategyA(int* arr) {
    int max = arr[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    printf("Max value: %d\n", max);
}

void strategyB(int* arr) {
    int min = arr[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    printf("Min value: %d\n", min);
}

int main() {
    srand(time(0));

    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
        printf("%d ", arr[i]);
    }
    printf("\n");

    Strategy* strategy = getInstance()->value % 2 == 0 ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    strategy->execute(arr);

    return 0;
}