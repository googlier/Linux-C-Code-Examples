#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void printEven(int value) {
    if (value % 2 == 0) {
        printf("Even: %d\n", value);
    }
}

void printOdd(int value) {
    if (value % 2 != 0) {
        printf("Odd: %d\n", value);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategy = singleton->value % 2 == 0 ? printEven : printOdd;
    strategy(singleton->value);

    return 0;
}