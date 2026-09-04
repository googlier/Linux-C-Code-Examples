#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int number;
} Number;

Number* createNumber(int num) {
    Number* number = (Number*)malloc(sizeof(Number));
    number->number = num;
    return number;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 10 = %d\n", num, num + 10);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern
    Number* num1 = createNumber(5);
    Number* num2 = createNumber(10);
    printf("Number 1: %d\n", num1->number);
    printf("Number 2: %d\n", num2->number);

    // Strategy Pattern
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 2;
    if (choice == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
    strategy->execute(num1->number);
    strategy->execute(num2->number);

    free(singleton);
    free(num1);
    free(num2);
    free(strategy);

    return 0;
}