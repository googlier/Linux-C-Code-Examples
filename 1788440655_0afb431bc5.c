#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Factory design pattern
typedef struct {
    void (*create)(void);
} Shape;

void CircleCreate(void) {
    printf("Circle created\n");
}

void SquareCreate(void) {
    printf("Square created\n");
}

Shape shapes[] = {
    {CircleCreate},
    {SquareCreate}
};

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* GetSingleton(void) {
    static Singleton instance = {42};
    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void OperationA(int x) {
    printf("Operation A: %d\n", x * x);
}

void OperationB(int x) {
    printf("Operation B: %d\n", x * x * x);
}

Strategy operations[] = {
    {OperationA},
    {OperationB}
};

int main(void) {
    srand(time(NULL));

    // Factory pattern usage
    int shapeType = rand() % 2;
    shapes[shapeType].create();

    // Singleton pattern usage
    Singleton* singleton = GetSingleton();
    printf("Singleton value: %d\n", singleton->value);

    // Strategy pattern usage
    int operationType = rand() % 2;
    operations[operationType].operation(singleton->value);

    return 0;
}