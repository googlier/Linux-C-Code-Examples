#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getSingleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    int (*operation)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = {
    {add},
    {subtract}
};

int executeStrategy(int a, int b, int strategyIndex) {
    return strategies[strategyIndex].operation(a, b);
}

int main() {
    srand(time(0));

    Singleton* singleton = getSingleton();
    printf("Singleton Value: %d\n", singleton->value);

    int a = rand() % 50;
    int b = rand() % 50;
    int strategyIndex = rand() % 2;

    int result = executeStrategy(a, b, strategyIndex);
    printf("Result of Strategy %d: %d\n", strategyIndex, result);

    free(singleton);
    return 0;
}