#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape *);
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Square {
    Shape base;
} Square;

void drawCircle(Shape *shape) {
    printf("Drawing Circle\n");
}

void drawSquare(Shape *shape) {
    printf("Drawing Square\n");
}

Shape* createShape(int type) {
    Shape *shape;
    if (type == 1) {
        shape = (Shape *)malloc(sizeof(Circle));
        ((Circle *)shape)->base.draw = drawCircle;
    } else if (type == 2) {
        shape = (Shape *)malloc(sizeof(Square));
        ((Square *)shape)->base.draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Example
    Singleton *singletonInstance1 = getInstance(10);
    Singleton *singletonInstance2 = getInstance(20);
    printf("Singleton Value: %d\n", singletonInstance1->value);
    printf("Singleton Value: %d\n", singletonInstance2->value);

    // Factory Pattern Example
    Shape *shape1 = createShape(rand() % 2 + 1);
    shape1->draw(shape1);
    free(shape1);

    return 0;
}