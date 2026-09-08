#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct {
    void (*create)();
} Shape;

void createCircle() {
    printf("Circle created\n");
}

void createSquare() {
    printf("Square created\n");
}

Shape shapes[2] = {{createCircle}, {createSquare}};

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int initialValue) {
    static Singleton instance;
    if (instance.value == 0) {
        instance.value = initialValue;
    }
    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeAddition(int a, int b) {
    printf("Result: %d\n", a + b);
}

void executeSubtraction(int a, int b) {
    printf("Result: %d\n", a - b);
}

Strategy strategies[2] = {{executeAddition}, {executeSubtraction}};

int main() {
    srand(time(NULL));
    int shapeIndex = rand() % 2;
    int strategyIndex = rand() % 2;
    int initialValue = rand() % 100;

    shapes[shapeIndex].create();
    getInstance(initialValue)->value;
    strategies[strategyIndex].execute(initialValue, initialValue);

    return 0;
}