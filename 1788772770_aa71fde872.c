#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instance.value = rand();
        instanceCount++;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Executing Strategy B: %d\n", x);
}

Strategy* getStrategy(char* strategyType) {
    if (strcmp(strategyType, "A") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
        return strategy;
    } else if (strcmp(strategyType, "B") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    Shape* shape = createShape("circle");
    shape->draw();
    free(shape);

    // Strategy Pattern Usage
    Strategy* strategy = getStrategy("A");
    strategy->execute(42);
    free(strategy);

    return 0;
}