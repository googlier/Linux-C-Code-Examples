#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*generate)(int*);
} Shape;

void generateCircle(int *radius) {
    *radius = rand() % MAX;
    printf("Circle radius: %d\n", *radius);
}

void generateSquare(int *side) {
    *side = rand() % MAX;
    printf("Square side: %d\n", *side);
}

Shape shapes[] = {
    {generateCircle},
    {generateSquare}
};

// Strategy Design Pattern
typedef struct {
    void (*execute)(int*);
} Strategy;

void strategyA(int *data) {
    *data += 10;
}

void strategyB(int *data) {
    *data -= 10;
}

Strategy strategies[] = {
    {strategyA},
    {strategyB}
};

int main() {
    srand(time(NULL));

    // Singleton
    Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Factory
    int shapeChoice = rand() % 2;
    shapes[shapeChoice].generate(NULL);

    // Strategy
    int data = rand() % MAX;
    int strategyChoice = rand() % 2;
    strategies[strategyChoice].execute(&data);
    printf("Strategy modified data: %d\n", data);

    return 0;
}