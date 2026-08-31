#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawRectangle() {
    printf("Drawing a Rectangle\n");
}

Shape* createShape(char type) {
    Shape *shape;
    switch(type) {
        case 'C':
            shape = (Shape *)malloc(sizeof(Shape));
            shape->draw = drawCircle;
            break;
        case 'R':
            shape = (Shape *)malloc(sizeof(Shape));
            shape->draw = drawRectangle;
            break;
        default:
            printf("Unknown Shape\n");
            return NULL;
    }
    return shape;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy* getStrategy(char type) {
    Strategy *strategy;
    switch(type) {
        case 'A':
            strategy = (Strategy *)malloc(sizeof(Strategy));
            strategy->execute = strategyA;
            break;
        case 'B':
            strategy = (Strategy *)malloc(sizeof(Strategy));
            strategy->execute = strategyB;
            break;
        default:
            printf("Unknown Strategy\n");
            return NULL;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Shape *shape = createShape('C');
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    Strategy *strategy = getStrategy('A');
    if (strategy != NULL) {
        strategy->execute(42);
        free(strategy);
    }

    return 0;
}