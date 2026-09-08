#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int(*add)(int, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    if (instance.data == 0) {
        instance.data = 10;
        instance.add = (int(*)(int, int))(&instance.data);
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    int(*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* getStrategy(char operation) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (operation == '+') {
        strategy->operation = add;
    } else {
        strategy->operation = subtract;
    }
    return strategy;
}

int main() {
    srand(time(0));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    char operation = (rand() % 2 == 0) ? '+' : '-';

    Strategy* strategy = getStrategy(operation);
    Singleton* singleton = getInstance();
    int result = strategy->operation(num1, num2) + singleton->add(num1, num2);

    printf("Result: %d\n", result);

    free(strategy);
    return 0;
}