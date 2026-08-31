```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    Shape *shape = (Shape *)malloc(sizeof(Shape));
    if (type == 'C') {
        shape->draw = drawCircle;
    } else {
        shape->draw = drawSquare;
    }
    return shape;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data);
}

Strategy* getStrategy(char type) {
    Strategy *strategy = (Strategy *)malloc(sizeof(Strategy));
    if (type == 'A') {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
    return strategy;
}

int main() {
    srand(time(0));

    // Singleton Pattern
    Singleton *singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern
    Shape *shape = createShape('C');
    shape->draw();

    // Strategy Pattern
    Strategy *strategy = getStrategy('A');
    strategy->execute(rand() % ARRAY_SIZE);

    free(shape);
    free(strategy);

    return 0;
}
```