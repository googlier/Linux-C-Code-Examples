#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        instance.size = SIZE;
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value * value);
}

void executeStrategy(Strategy *strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    Strategy strategies[] = { {strategy1}, {strategy2} };
    int randomStrategy = rand() % 2;

    printf("Data: ");
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    executeStrategy(&strategies[randomStrategy], singleton->data[rand() % SIZE]);

    return 0;
}