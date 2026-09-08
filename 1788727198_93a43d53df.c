#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createCircle() {
    printf("Circle Created\n");
}

void createSquare() {
    printf("Square Created\n");
}

Factory shapes[] = {
    {createCircle},
    {createSquare}
};

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeAdd(int a, int b) {
    printf("Add: %d\n", a + b);
}

void executeSubtract(int a, int b) {
    printf("Subtract: %d\n", a - b);
}

Strategy operations[] = {
    {executeAdd},
    {executeSubtract}
};

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Usage
    int shapeType = rand() % 2;
    shapes[shapeType].create();

    // Strategy Usage
    int operationType = rand() % 2;
    operations[operationType].execute(10, 5);

    return 0;
}