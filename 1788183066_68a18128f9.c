#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int val) {
    printf("Strategy A: %d\n", val * 2);
}

void strategyB(int val) {
    printf("Strategy B: %d\n", val + 10);
}

Strategy getStrategy(char choice) {
    if (choice == 'A') return strategyA;
    else return strategyB;
}

int main() {
    srand(time(NULL));
    int randomVal = rand() % 100;

    Singleton *singleton = getInstance(randomVal);
    printf("Singleton Value: %d\n", singleton->value);

    char choice = rand() % 2 + 'A';
    Strategy strategy = getStrategy(choice);
    strategy(randomVal);

    return 0;
}