#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int id;
    void (*operation)();
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* createShape(int type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (type == 1) {
        shape->id = 1;
        shape->operation = drawCircle;
    } else if (type == 2) {
        shape->id = 2;
        shape->operation = drawSquare;
    } else {
        shape->id = -1;
        shape->operation = NULL;
    }
    return shape;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy getStrategy(int type) {
    Strategy strategy;
    if (type == 1) {
        strategy.execute = strategyA;
    } else if (type == 2) {
        strategy.execute = strategyB;
    } else {
        strategy.execute = NULL;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Shape* circle = createShape(1);
    Shape* square = createShape(2);
    if (circle->id != -1) {
        circle->operation();
    }
    if (square->id != -1) {
        square->operation();
    }

    Strategy strategy = getStrategy(1);
    if (strategy.execute != NULL) {
        strategy.execute();
    }

    free(singleton);
    free(circle);
    free(square);

    return 0;
}