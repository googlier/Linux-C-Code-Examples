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
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(struct Shape *shape) {
    Circle *circle = (Circle*)shape;
    printf("Drawing Circle with value: %d\n", circle->shape.value);
}

void drawSquare(struct Shape *shape) {
    Square *square = (Square*)shape;
    printf("Drawing Square with value: %d\n", square->shape.value);
}

Shape* createShape(int type, int value) {
    if (type == 1) {
        Shape *circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        circle->value = value;
        return circle;
    } else if (type == 2) {
        Shape *square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        square->value = value;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int type = rand() % 2 + 1;
    int value = rand() % 100;

    Shape *shape = createShape(type, value);
    shape->draw(shape);

    Singleton *singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    free(shape);

    return 0;
}