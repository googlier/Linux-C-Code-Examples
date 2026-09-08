#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 42;
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int num) {
    printf("Strategy A: %d\n", num);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num);
}

Strategy getStrategy(int choice) {
    if (choice == 0) return strategyA;
    else return strategyB;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategy = getStrategy(choice);
    strategy(singleton->value);

    return 0;
}